/*
 * AdventureQuest Worlds: Sega Master System demake
 * Target: Sega Master System Mode 4, devkitSMS / SMSlib, SDCC
 *
 * AQW opening wording and sequence reference:
 * https://aqwwiki.wikidot.com/legend-foretold
 * Newbie and Dogear quest reference:
 * https://aqwwiki.wikidot.com/newbie
 * https://aqwwiki.wikidot.com/dogear-s-quests
 *
 * Art, timing and combat values are demake adaptations, not original AQW assets.
 */

#include <stdint.h>
#include "SMSlib.h"

#define MAP_W 32
#define MAP_H 24
#define BG_TILE_BASE 96
#define BG_TILE_COUNT 13
#define SPRITE_TILE_COUNT 4

/* PAL Master Systems run at 50 frames/second: 100 frames = 2 seconds. */
#define ATTACK_TICKS 100
#define SKILL_COST 20
#define SKILL_COOLDOWN ATTACK_TICKS
#define PLAYER_MAX_HP 20
#define PLAYER_MAX_MANA 100

enum {
  TILE_SKY = BG_TILE_BASE,
  TILE_GRASS,
  TILE_PATH,
  TILE_TRUNK,
  TILE_LEAVES,
  TILE_STONE,
  TILE_MOUNTAIN,
  TILE_CASTLE,
  TILE_LIGHTNING,
  TILE_SUN,
  TILE_CLIFF,
  TILE_DUST,
  TILE_PANEL
};

enum {
  SPR_PLAYER = 0,
  SPR_SLIME = 1,
  SPR_DOGEAR = 2,
  SPR_HERO_RAISED = 3
};

enum {
  QUEST_UNACCEPTED = 0,
  QUEST_ACTIVE,
  QUEST_READY,
  QUEST_COMPLETE
};

static unsigned char bg_patterns[BG_TILE_COUNT * 32];
static unsigned char sprite_patterns[SPRITE_TILE_COUNT * 32];
static unsigned char pixel_tile[64];

static const unsigned char bg_palette[16] = {
  RGB(0,0,0), RGB(0,0,2), RGB(0,1,3), RGB(0,3,0),
  RGB(1,3,1), RGB(2,1,0), RGB(3,2,0), RGB(1,1,1),
  RGB(2,2,2), RGB(3,3,0), RGB(0,2,1), RGB(3,1,0),
  RGB(3,3,3), RGB(3,2,1), RGB(0,2,3), RGB(1,0,0)
};

static const unsigned char sprite_palette[16] = {
  RGB(0,0,0), RGB(0,0,0), RGB(0,1,3), RGB(3,2,1),
  RGB(0,0,0), RGB(0,3,0), RGB(1,3,1), RGB(3,3,0),
  RGB(0,0,0), RGB(0,1,2), RGB(1,2,3), RGB(3,3,3),
  RGB(0,0,0), RGB(3,1,0), RGB(3,2,0), RGB(3,3,3)
};

/* AQW-derived quest and prototype combat state. */
static unsigned char quest_state = QUEST_UNACCEPTED;
static unsigned char jars_of_slime = 0;
static unsigned int player_gold = 0;
static unsigned int player_exp = 0;
static unsigned char player_hp = PLAYER_MAX_HP;
static unsigned char player_mana = PLAYER_MAX_MANA;

static unsigned char player_x = 15;
static unsigned char player_y = 15;
static unsigned char player_facing = 0;
static unsigned char move_repeat = 0;

static const unsigned char slime_x[2] = { 7, 10 };
static const unsigned char slime_y[2] = { 15, 14 };
static unsigned char slime_alive[2] = { 1, 1 };
static unsigned char slime_hp[2] = { 12, 12 };
static unsigned char slime_respawn[2] = { 0, 0 };

static unsigned char target_slime = 0;
static unsigned char player_attack_timer = 0;
static unsigned char enemy_attack_timer = 0;
static unsigned char skill_cooldown = 0;

static unsigned char intro_skipped = 0;

static void encode_4bpp(const unsigned char *pixels, unsigned char *dst) {
  unsigned char plane, row, col;
  for (plane = 0; plane < 4; ++plane) {
    for (row = 0; row < 8; ++row) {
      unsigned char bits = 0;
      for (col = 0; col < 8; ++col) {
        if (pixels[(row * 8) + col] & (1 << plane))
          bits |= (unsigned char)(0x80 >> col);
      }
      dst[(plane * 8) + row] = bits;
    }
  }
}

static void build_background_patterns(void) {
  unsigned char tile, x, y;
  for (tile = 0; tile < BG_TILE_COUNT; ++tile) {
    for (y = 0; y < 8; ++y) {
      for (x = 0; x < 8; ++x) {
        unsigned char c = 1;
        switch (tile) {
          case 0: c = ((x * 3 + y * 5) % 29 == 0) ? 12 : 1; break;
          case 1: c = ((x + y * 3) % 17 == 0) ? 4 : 3; break;
          case 2: c = ((x * 5 + y) % 13 == 0) ? 6 : 5; break;
          case 3: c = (x % 3 == 0) ? 5 : 15; break;
          case 4: c = ((x + y) % 5 == 0) ? 14 : 4; break;
          case 5: c = ((x + y * 2) % 7 == 0) ? 8 : 7; break;
          case 6: c = (y < 2 && x > 1 && x < 7) ? 8 : 2; break;
          case 7: c = ((x == 3 || x == 6) && (y == 3 || y == 5)) ? 9 : 7; break;
          case 8: c = ((x == 3 && y < 4) || (x == 4 && y >= 3 && y < 7) ||
                       (x == 5 && y >= 6)) ? 13 : 1; break;
          case 9: c = ((x == 0 || x == 7 || y == 0 || y == 7)) ? 13 : 9; break;
          case 10: c = (x % 4 == 0) ? 7 : 15; break;
          case 11: c = ((x + y) % 3 == 0) ? 8 : 7; break;
          default: c = 0; break;
        }
        pixel_tile[(y * 8) + x] = c;
      }
    }
    encode_4bpp(pixel_tile, &bg_patterns[tile * 32]);
  }
}

static void build_sprite_patterns(void) {
  unsigned char tile, x, y;
  for (tile = 0; tile < SPRITE_TILE_COUNT; ++tile) {
    for (y = 0; y < 8; ++y) {
      for (x = 0; x < 8; ++x) {
        unsigned char c = 0;
        if (tile == SPR_PLAYER || tile == SPR_HERO_RAISED) {
          if (y >= 1 && y <= 3 && x >= 2 && x <= 5) c = 1;
          if (y >= 4 && y <= 6 && x >= 1 && x <= 6) c = 2;
          if (y >= 2 && y <= 3 && x >= 3 && x <= 4) c = 3;
          if (tile == SPR_HERO_RAISED && x == 0 && y <= 3) c = 2;
        } else if (tile == SPR_SLIME) {
          if (y >= 3 && y <= 6 && x >= 1 && x <= 6) c = 5;
          if (y == 2 && x >= 2 && x <= 5) c = 5;
          if ((x == 2 || x == 5) && y == 4) c = 8;
          if (y == 6 && x >= 2 && x <= 5) c = 6;
        } else {
          if (y >= 2 && y <= 6 && x >= 2 && x <= 5) c = 9;
          if (y <= 3 && (x == 1 || x == 6)) c = 10;
          if (y == 1 && (x == 2 || x == 5)) c = 10;
          if (y == 3 && (x == 3 || x == 4)) c = 11;
        }
        pixel_tile[(y * 8) + x] = c;
      }
    }
    encode_4bpp(pixel_tile, &sprite_patterns[tile * 32]);
  }
}

static void wait_frames(unsigned char frames) {
  while (frames--) {
    if (SMS_getKeysStatus() & PORT_A_KEY_1) {
      intro_skipped = 1;
      return;
    }
    SMS_waitForVBlank();
  }
}

static void clear_map(void) {
  unsigned char x, y;
  for (y = 0; y < MAP_H; ++y)
    for (x = 0; x < MAP_W; ++x)
      SMS_setTileatXY(x, y, 0);
}

static void fill_rect(unsigned char x, unsigned char y,
                      unsigned char w, unsigned char h,
                      unsigned int tile) {
  unsigned char xx, yy;
  for (yy = y; yy < (unsigned char)(y + h); ++yy)
    for (xx = x; xx < (unsigned char)(x + w); ++xx)
      SMS_setTileatXY(xx, yy, tile);
}

static void print_at(unsigned char x, unsigned char y, const char *s) {
  SMS_setNextTileatXY(x, y);
  SMS_print((const unsigned char *)s);
}

static void draw_opening_scene(void) {
  clear_map();
  fill_rect(0, 0, MAP_W, MAP_H, TILE_SKY);
  fill_rect(2, 13, 8, 5, TILE_CASTLE);
  fill_rect(4, 11, 4, 2, TILE_CASTLE);
  fill_rect(18, 9, 14, 15, TILE_CLIFF);
  fill_rect(17, 8, 3, 1, TILE_CLIFF);
  print_at(3, 2, "*       *       *");
  print_at(2, 5, "        *");
  SMS_initSprites();
  SMS_addSprite(112, 80, SPR_PLAYER);
  SMS_waitForVBlank();
  SMS_copySpritestoSAT();
}

static void draw_caption(const unsigned char *line1, const unsigned char *line2) {
  fill_rect(0, 20, MAP_W, 4, TILE_PANEL);
  print_at(3, 20, line1);
  if (line2) print_at(5, 21, line2);
}

static void show_first_narration(void) {
  draw_caption("Legend fortold", "foretold...");
  wait_frames(100);
  if (intro_skipped) return;
  draw_caption("In the time of", "Chaos...");
  wait_frames(100);
}

static void show_second_narration(void) {
  draw_caption("A Hero will rise...", 0);
  wait_frames(100);
}

static void show_title(void) {
  clear_map();
  SMS_initSprites();
  SMS_waitForVBlank();
  SMS_copySpritestoSAT();
  fill_rect(0, 0, MAP_W, MAP_H, TILE_SKY);
  print_at(8, 8, "AdventureQuest");
  print_at(12, 10, "WORLDS");
  print_at(9, 13, "The 13 Lords of");
  print_at(14, 14, "Chaos");
  wait_frames(160);
}

static void animate_fall(void) {
  unsigned char frame;
  draw_opening_scene();
  fill_rect(16, 5, 1, 4, TILE_LIGHTNING);
  wait_frames(8);
  if (intro_skipped) return;
  fill_rect(16, 5, 1, 4, TILE_SKY);
  fill_rect(27, 2, 2, 2, TILE_SUN);
  fill_rect(18, 16, 2, 1, TILE_STONE);

  for (frame = 0; frame < 6; ++frame) {
    SMS_initSprites();
    SMS_addSprite((unsigned char)(112 + frame * 8),
                  (unsigned char)(80 + frame * 13), SPR_HERO_RAISED);
    if (frame == 4) fill_rect(18, 16, 2, 1, TILE_SKY);
    SMS_waitForVBlank();
    SMS_copySpritestoSAT();
    wait_frames(12);
    if (intro_skipped) return;
  }
  SMS_initSprites();
  SMS_waitForVBlank();
  SMS_copySpritestoSAT();
  fill_rect(22, 21, 3, 2, TILE_DUST);
  wait_frames(35);
}

static void draw_newbie_map(void) {
  unsigned char x;
  clear_map();
  fill_rect(0, 0, MAP_W, MAP_H, TILE_GRASS);
  fill_rect(0, 0, MAP_W, 6, TILE_SKY);
  fill_rect(3, 3, 6, 3, TILE_MOUNTAIN);
  fill_rect(22, 2, 7, 4, TILE_MOUNTAIN);

  /* Forest framing and trunks. */
  fill_rect(0, 2, 4, 5, TILE_LEAVES);
  fill_rect(1, 6, 2, 8, TILE_TRUNK);
  fill_rect(5, 0, 4, 4, TILE_LEAVES);
  fill_rect(7, 4, 1, 5, TILE_TRUNK);
  fill_rect(27, 0, 5, 5, TILE_LEAVES);
  fill_rect(29, 5, 2, 9, TILE_TRUNK);
  fill_rect(20, 1, 3, 3, TILE_LEAVES);
  fill_rect(21, 4, 1, 5, TILE_TRUNK);

  /* Winding Newbie dirt path. */
  fill_rect(0, 14, 8, 4, TILE_PATH);
  fill_rect(6, 12, 8, 4, TILE_PATH);
  fill_rect(12, 13, 8, 4, TILE_PATH);
  fill_rect(18, 14, 8, 4, TILE_PATH);
  fill_rect(24, 16, 8, 4, TILE_PATH);

  /* Stones along the path. */
  SMS_setTileatXY(5, 19, TILE_STONE);
  SMS_setTileatXY(12, 18, TILE_STONE);
  SMS_setTileatXY(20, 19, TILE_STONE);
  SMS_setTileatXY(25, 12, TILE_STONE);

  /* Quest marker above Dogear. */
  print_at(26, 11, "!");
}

static unsigned char dogear_adjacent(void) {
  unsigned char dx = player_x > 27 ? player_x - 27 : 27 - player_x;
  unsigned char dy = player_y > 14 ? player_y - 14 : 14 - player_y;
  return (unsigned char)(dx + dy == 1);
}

static unsigned char slime_adjacent(void) {
  unsigned char i;
  for (i = 0; i < 2; ++i) {
    unsigned char dx = player_x > slime_x[i] ? player_x - slime_x[i] : slime_x[i] - player_x;
    unsigned char dy = player_y > slime_y[i] ? player_y - slime_y[i] : slime_y[i] - player_y;
    if (slime_alive[i] && dx + dy == 1) return i + 1;
  }
  return 0;
}

static unsigned char blocked(unsigned char x, unsigned char y) {
  if (x < 1 || x > 30 || y < 6 || y > 22) return 1;
  if ((x <= 2 && y >= 6 && y <= 13) ||
      (x == 7 && y >= 4 && y <= 8) ||
      (x == 21 && y >= 4 && y <= 8) ||
      (x >= 29 && y >= 5 && y <= 13)) return 1;
  if ((x == 27 && y == 14) ||
      (x == 5 && y == 19) || (x == 12 && y == 18) ||
      (x == 20 && y == 19) || (x == 25 && y == 12)) return 1;
  if (slime_alive[0] && x == slime_x[0] && y == slime_y[0]) return 1;
  if (slime_alive[1] && x == slime_x[1] && y == slime_y[1]) return 1;
  return 0;
}

static void wait_for_action(void) {
  while (SMS_getKeysStatus() & (PORT_A_KEY_1 | PORT_A_KEY_2))
    SMS_waitForVBlank();
}

static unsigned char wait_for_choice(void) {
  unsigned int keys;
  wait_for_action();
  for (;;) {
    keys = SMS_getKeysPressed();
    if (keys & PORT_A_KEY_1) {
      wait_for_action();
      return 1;
    }
    if (keys & PORT_A_KEY_2) {
      wait_for_action();
      return 2;
    }
    SMS_waitForVBlank();
  }
}

static void show_dogear_dialogue(void) {
  fill_rect(0, 18, MAP_W, 6, TILE_PANEL);
  print_at(1, 18, "Dogear");

  if (quest_state == QUEST_UNACCEPTED) {
    print_at(1, 19, "Jars of Slime");
    print_at(1, 20, "Bring me 8 jars!");
    print_at(1, 21, "1: Accept");
    print_at(1, 22, "2: Leave");
    if (wait_for_choice() == 1) quest_state = QUEST_ACTIVE;
  } else if (quest_state == QUEST_ACTIVE) {
    print_at(1, 19, "Jars of Slime");
    print_at(1, 20, "Collected:");
    SMS_setNextTileatXY(12, 20);
    SMS_putchar((unsigned char)('0' + jars_of_slime));
    print_at(14, 20, "/8");
    print_at(1, 22, "1: Close");
    wait_for_choice();
  } else if (quest_state == QUEST_READY) {
    print_at(1, 19, "That's the lot!");
    print_at(1, 20, "50 Gold / 50 XP");
    print_at(1, 22, "1: Claim");
    if (wait_for_choice() == 1) {
      player_gold += 50;
      player_exp += 50;
      quest_state = QUEST_COMPLETE;
    }
  } else {
    print_at(1, 19, "Thanks, Hero!");
    print_at(1, 20, "Quest complete.");
    print_at(1, 22, "1: Close");
    wait_for_choice();
  }
  draw_newbie_map();
}

static void render_sprites(void) {
  SMS_initSprites();
  SMS_addSprite((unsigned char)(player_x * 8), (unsigned char)(player_y * 8), SPR_PLAYER);
  if (slime_alive[0])
    SMS_addSprite((unsigned char)(slime_x[0] * 8), (unsigned char)(slime_y[0] * 8), SPR_SLIME);
  if (slime_alive[1])
    SMS_addSprite((unsigned char)(slime_x[1] * 8), (unsigned char)(slime_y[1] * 8), SPR_SLIME);
  SMS_addSprite(216, 112, SPR_DOGEAR);
}

static void update_respawns(void) {
  unsigned char i;
  for (i = 0; i < 2; ++i) {
    if (!slime_alive[i] && slime_respawn[i]) {
      --slime_respawn[i];
      if (!slime_respawn[i]) {
        slime_alive[i] = 1;
        slime_hp[i] = 12;
      }
    }
  }
}

static void defeat_slime(unsigned char index) {
  slime_alive[index] = 0;
  slime_respawn[index] = 90;
  target_slime = 0;
  player_attack_timer = 0;
  enemy_attack_timer = 0;
  if (quest_state == QUEST_ACTIVE && jars_of_slime < 8) {
    ++jars_of_slime; /* Prototype drop is guaranteed; AQW drop chance is not replicated. */
    if (jars_of_slime == 8) quest_state = QUEST_READY;
  }
}

static void hit_target(unsigned char damage) {
  unsigned char index;
  if (!target_slime) return;
  index = target_slime - 1;
  if (damage >= slime_hp[index]) slime_hp[index] = 0;
  else slime_hp[index] -= damage;

  if (player_mana <= PLAYER_MAX_MANA - 5) player_mana += 5;
  else player_mana = PLAYER_MAX_MANA;

  if (!slime_hp[index]) defeat_slime(index);
}

static unsigned char player_in_range(unsigned char index) {
  unsigned char dx = player_x > slime_x[index] ? player_x - slime_x[index] : slime_x[index] - player_x;
  unsigned char dy = player_y > slime_y[index] ? player_y - slime_y[index] : slime_y[index] - player_y;
  return (unsigned char)(dx + dy == 1 && slime_alive[index]);
}

static void update_combat(unsigned int pressed) {
  unsigned char index;
  if (skill_cooldown) --skill_cooldown;

  if (pressed & PORT_A_KEY_1) {
    unsigned char nearby = slime_adjacent();
    if (nearby && target_slime != nearby) {
      target_slime = nearby;
      player_attack_timer = 0;
      enemy_attack_timer = 0;
    }
  }
  if (!target_slime) return;

  index = target_slime - 1;
  if (!slime_alive[index]) {
    target_slime = 0;
    return;
  }
  if (!player_in_range(index)) {
    player_attack_timer = 0;
    enemy_attack_timer = 0;
    return;
  }

  if (++player_attack_timer >= ATTACK_TICKS) {
    player_attack_timer = 0;
    hit_target(4);
    if (!target_slime) return;
  }

  if ((pressed & PORT_A_KEY_2) && player_mana >= SKILL_COST && !skill_cooldown) {
    player_mana -= SKILL_COST;
    skill_cooldown = SKILL_COOLDOWN;
    hit_target(6);
    if (!target_slime) return;
  }

  if (++enemy_attack_timer >= ATTACK_TICKS) {
    enemy_attack_timer = 0;
    if (player_hp > 2) player_hp -= 2;
    else player_hp = 0;
    if (player_mana <= PLAYER_MAX_MANA - 5) player_mana += 5;
    else player_mana = PLAYER_MAX_MANA;
    if (!player_hp) {
      player_hp = PLAYER_MAX_HP;
      player_x = 15;
      player_y = 15;
      target_slime = 0;
      player_attack_timer = 0;
      enemy_attack_timer = 0;
    }
  }
}

static void run_game(void) {
  unsigned int keys, pressed;
  for (;;) {
    keys = SMS_getKeysStatus();
    pressed = SMS_getKeysPressed();

    update_respawns();
    update_combat(pressed);

    if ((pressed & PORT_A_KEY_1) && dogear_adjacent() && !target_slime) {
      show_dogear_dialogue();
      render_sprites();
      SMS_waitForVBlank();
      SMS_copySpritestoSAT();
      continue;
    }

    if (keys & (PORT_A_KEY_LEFT | PORT_A_KEY_RIGHT | PORT_A_KEY_UP | PORT_A_KEY_DOWN)) {
      if (!move_repeat) {
        unsigned char nx = player_x, ny = player_y;
        if (keys & PORT_A_KEY_LEFT) { if (nx) --nx; }
        else if (keys & PORT_A_KEY_RIGHT) ++nx;
        else if (keys & PORT_A_KEY_UP) { if (ny) --ny; }
        else if (keys & PORT_A_KEY_DOWN) ++ny;
        if (!blocked(nx, ny)) { player_x = nx; player_y = ny; }
        move_repeat = 8;
      } else {
        --move_repeat;
      }
    } else {
      move_repeat = 0;
    }

    render_sprites();
    SMS_waitForVBlank();
    SMS_copySpritestoSAT();
  }
}

static void initialize_game(void) {
  SMS_displayOff();
  SMS_setSpriteMode(SPRITEMODE_NORMAL);
  SMS_useFirstHalfTilesforSprites(0);

  SMS_autoSetUpTextRenderer();
  SMS_displayOff();

  build_background_patterns();
  build_sprite_patterns();

  SMS_loadTiles(bg_patterns, BG_TILE_BASE, sizeof(bg_patterns));
  SMS_loadTiles(sprite_patterns, 256, sizeof(sprite_patterns));
  SMS_loadBGPalette(bg_palette);
  SMS_loadSpritePalette(sprite_palette);
  SMS_setBGPaletteColor(0, RGB(0,0,0));
  SMS_setBGPaletteColor(1, RGB(3,3,3));

  SMS_displayOn();
}

void main(void) {
  initialize_game();

  draw_opening_scene();
  show_first_narration();
  if (!intro_skipped) show_second_narration();
  if (!intro_skipped) {
    SMS_initSprites();
    SMS_addSprite(112, 80, SPR_HERO_RAISED);
    SMS_waitForVBlank();
    SMS_copySpritestoSAT();
    fill_rect(16, 5, 1, 4, TILE_LIGHTNING);
    wait_frames(12);
    if (!intro_skipped) show_title();
    if (!intro_skipped) animate_fall();
  }

  draw_newbie_map();
  run_game();
}

/* Product code 0123, revision 0. */
SMS_EMBED_SEGA_ROM_HEADER(123, 0);
SMS_EMBED_SDSC_HEADER(1, 0, 2026, 12, 20,
                      "Melody-Stryx", "AQWorlds Demake",
                      "AdventureQuest Worlds single-player demake for Sega Master System.");
