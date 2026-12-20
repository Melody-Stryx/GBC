/*
 * AQWorlds GBC demake - opening cinematic prototype.
 *
 * Source for story order and wording:
 * https://aqwwiki.wikidot.com/legend-foretold
 *
 * The Wiki documents the scene beats and the Newbie destination.
 * Pixel artwork, palette choices and timing are GBC adaptations.
 */

#include <stdint.h>
#include "gb/types.h"
#include "gb/hardware.h"
#include "gb/gb.h"
#include "gb/cgb.h"
#include "gbtext.h"

#define SCREEN_W 20
#define SCREEN_H 18

/* Scene tiles 0-20. Text font starts at tile 0x20. */
static const uint8_t scene_tiles[] = {
  /* 0: empty sky */
  0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
  0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,

  /* 1: small star */
  0x00,0x00, 0x10,0x00, 0x38,0x00, 0x10,0x00,
  0x00,0x00, 0x10,0x00, 0x00,0x00, 0x00,0x00,

  /* 2: castle wall, colour 2 */
  0x00,0xFF, 0x00,0xFF, 0x00,0xFF, 0x00,0xFF,
  0x00,0xFF, 0x00,0xFF, 0x00,0xFF, 0x00,0xFF,

  /* 3: castle roof, colour 2 */
  0x00,0x18, 0x00,0x3C, 0x00,0x7E, 0x00,0xFF,
  0x00,0xFF, 0x00,0xFF, 0x00,0xFF, 0x00,0xFF,

  /* 4: lit castle window, colour 1 */
  0x00,0x00, 0x18,0x00, 0x18,0x00, 0x18,0x00,
  0x18,0x00, 0x18,0x00, 0x00,0x00, 0x00,0x00,

  /* 5: dark mountain mass, colour 3 */
  0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF,
  0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF,

  /* 6: diagonal mountain edge */
  0x00,0x01, 0x00,0x03, 0x00,0x07, 0x00,0x0F,
  0x00,0x1F, 0x00,0x3F, 0x00,0x7F, 0x00,0xFF,

  /* 7: Hero silhouette */
  0x18,0x18, 0x18,0x18, 0x3C,0x3C, 0x18,0x18,
  0x3C,0x3C, 0x24,0x24, 0x24,0x24, 0x66,0x66,

  /* 8: Hero with left arm raised */
  0x08,0x08, 0x18,0x18, 0x3C,0x3C, 0x18,0x18,
  0x3C,0x3C, 0x24,0x24, 0x24,0x24, 0x66,0x66,

  /* 9: lightning flash */
  0x10,0x00, 0x30,0x00, 0x70,0x00, 0x3C,0x00,
  0x18,0x00, 0x1C,0x00, 0x0E,0x00, 0x04,0x00,

  /* 10: jutting rock */
  0x00,0x00, 0x00,0x18, 0x00,0x3C, 0x00,0x7E,
  0x00,0xFF, 0x00,0xFF, 0x00,0x7E, 0x00,0x3C,

  /* 11: rising sun */
  0x00,0x00, 0x18,0x00, 0x3C,0x00, 0x7E,0x00,
  0x7E,0x00, 0x3C,0x00, 0x18,0x00, 0x00,0x00,

  /* 12: dust cloud */
  0x00,0x00, 0x00,0x00, 0x18,0x00, 0x3C,0x00,
  0x7E,0x00, 0xFF,0x00, 0x7E,0x00, 0x00,0x00,

  /* 13 grass, 14 sky, 15 mountain, 16 bark, 17 leaves, 18 path,
     19 pebble, 20 Dogear-like blue silhouette from Newbie reference. */
  0x00,0x00,0x00,0x00,0x08,0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x00,0x00,0x00,0x00,
  0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,
  0x00,0x00,0x10,0x00,0x38,0x00,0x7C,0x00,0xFE,0x00,0xFF,0x00,0xFF,0x00,0xFF,0x00,
  0x3C,0x00,0x3C,0x00,0x7E,0x00,0x7E,0x00,0x3C,0x00,0x3C,0x00,0x7E,0x00,0x7E,0x00,
  0x18,0x00,0x3C,0x00,0x7E,0x00,0xFF,0x00,0x7E,0x00,0xFF,0x00,0x3C,0x00,0x18,0x00,
  0x00,0x00,0x00,0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x04,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x18,0x00,0x3C,0x00,0x3C,0x00,0x18,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x18,0x00,0x3C,0x00,0x7E,0x00,0x5A,0x00,0x7E,0x00,0x24,0x00,0x24,0x00
};

static const palette_color_t gbc_palettes[32] = {
  RGB(1,2,9), RGB(7,12,24), RGB(23,26,29), RGB(0,0,0),
  RGB(5,13,4), RGB(10,22,5), RGB(20,29,8), RGB(30,31,13),
  RGB(9,5,3), RGB(17,10,5), RGB(25,16,8), RGB(30,23,13),
  RGB(3,10,23), RGB(5,19,30), RGB(14,26,31), RGB(31,31,29),
  RGB(5,3,2), RGB(12,7,4), RGB(20,13,7), RGB(28,21,12),
  RGB(4,10,3), RGB(9,18,4), RGB(18,25,6), RGB(28,27,10),
  RGB(5,7,12), RGB(12,15,20), RGB(21,24,27), RGB(30,31,31),
  RGB(1,3,10), RGB(5,12,24), RGB(31,4,3), RGB(31,25,9)
};

static void put_colored_tile(uint8_t x, uint8_t y, uint8_t tile, uint8_t palette) {
  VBK_REG = 0;
  set_bkg_tile_xy(x, y, tile);
  VBK_REG = 1;
  set_bkg_tile_xy(x, y, palette);
  VBK_REG = 0;
}

static void fill_colored_rect(uint8_t x, uint8_t y, uint8_t w, uint8_t h,
                              uint8_t tile, uint8_t palette) {
  uint8_t xx, yy;
  for (yy = y; yy < (uint8_t)(y + h); ++yy)
    for (xx = x; xx < (uint8_t)(x + w); ++xx)
      put_colored_tile(xx, yy, tile, palette);
}

static uint8_t intro_skip_requested = 0;

static uint8_t wait_frames(uint8_t frames) {
  while (frames--) {
    if (joypad() & J_START) {
      intro_skip_requested = 1;
      return 1;
    }
    wait_vbl_done();
  }
  return 0;
}

static void clear_scene(void) {
  uint8_t x, y;
  for (y = 0; y < SCREEN_H; ++y) {
    for (x = 0; x < SCREEN_W; ++x) {
      set_bkg_tile_xy(x, y, 0);
    }
  }
}

static void clear_caption(void) {
  /* Text is drawn directly into the background tilemap, so clear every
     gameplay/dialogue row, including the bottom row used by combat prompts. */
  put_str(0, 12, "                    ");
  put_str(0, 13, "                    ");
  put_str(0, 14, "                    ");
  put_str(0, 15, "                    ");
  put_str(0, 16, "                    ");
  put_str(0, 17, "                    ");
}

static void draw_castle(void) {
  uint8_t x, y;

  /* Swordhaven's distant silhouette: towers, roofs and a central keep. */
  for (y = 9; y <= 12; ++y) {
    for (x = 2; x <= 7; ++x) set_bkg_tile_xy(x, y, 2);
  }

  set_bkg_tile_xy(2, 8, 3);
  set_bkg_tile_xy(3, 8, 3);
  set_bkg_tile_xy(6, 8, 3);
  set_bkg_tile_xy(7, 8, 3);

  set_bkg_tile_xy(4, 7, 3);
  set_bkg_tile_xy(5, 7, 3);
  set_bkg_tile_xy(4, 8, 2);
  set_bkg_tile_xy(5, 8, 2);

  set_bkg_tile_xy(3, 10, 4);
  set_bkg_tile_xy(6, 10, 4);
  set_bkg_tile_xy(4, 9, 4);
  set_bkg_tile_xy(5, 9, 4);
}

static void draw_cliff(void) {
  uint8_t y, x;
  for (y = 8; y < SCREEN_H; ++y) {
    uint8_t edge = (uint8_t)(10 + ((y - 8) / 3));
    set_bkg_tile_xy(edge, y, 6);
    for (x = (uint8_t)(edge + 1); x < SCREEN_W; ++x) {
      set_bkg_tile_xy(x, y, 5);
    }
  }
  /* A narrow ledge where the Hero is standing. */
  set_bkg_tile_xy(9, 8, 5);
  set_bkg_tile_xy(10, 8, 5);
}

static void draw_stars(void) {
  set_bkg_tile_xy(1, 2, 1);
  set_bkg_tile_xy(5, 3, 1);
  set_bkg_tile_xy(9, 1, 1);
  set_bkg_tile_xy(13, 3, 1);
  set_bkg_tile_xy(17, 1, 1);
  set_bkg_tile_xy(18, 6, 1);
  set_bkg_tile_xy(8, 5, 1);
  set_bkg_tile_xy(0, 7, 1);
}

static void draw_hero(uint8_t x, uint8_t y, uint8_t tile) {
  set_bkg_tile_xy(x, y, tile);
}

static void draw_opening_scene(void) {
  clear_scene();
  draw_stars();
  draw_castle();
  draw_cliff();
  draw_hero(9, 7, 7);
}

static void show_first_narration(void) {
  clear_caption();
  put_str(3, 13, "Legend fortold");
  put_str(5, 14, "foretold...");
  wait_frames(105);
  if (intro_skip_requested) return;

  clear_caption();
  put_str(3, 13, "In the time of");
  put_str(7, 14, "Chaos...");
  wait_frames(105);
}

static void show_second_narration(void) {
  clear_caption();
  put_str(1, 14, "A Hero will rise...");
  wait_frames(110);
}

static void show_title(void) {
  clear_scene();
  put_str(3, 6, "AdventureQuest");
  put_str(6, 8, "WORLDS");
  put_str(0, 10, "The 13 Lords of");
  put_str(7, 11, "Chaos");
  wait_frames(180);
}

static void animate_fall(void) {
  uint8_t frame;

  clear_scene();
  draw_castle();
  draw_cliff();
  draw_hero(9, 7, 8);

  /* The post-title lightning strike sends the Hero over the cliff. */
  set_bkg_tile_xy(10, 4, 9);
  wait_frames(5);
  set_bkg_tile_xy(10, 4, 0);
  wait_frames(3);
  set_bkg_tile_xy(10, 4, 9);
  wait_frames(5);
  set_bkg_tile_xy(10, 4, 0);

  /* Sunrise appears as the fall begins. */
  set_bkg_tile_xy(15, 2, 11);

  /* The jutting rock is visible before the Hero reaches it. */
  set_bkg_tile_xy(12, 12, 10);

  /* The Hero drops, strikes the rock, then bounces farther down. */
  for (frame = 0; frame < 5; ++frame) {
    uint8_t x = (uint8_t)(9 + frame);
    uint8_t y;

    if (frame < 3) y = (uint8_t)(7 + frame * 2);
    else y = (uint8_t)(12 + (frame - 3) * 2);

    draw_hero(x, y, 7);
    wait_frames(12);
    if (intro_skip_requested) return;
    set_bkg_tile_xy(x, y, 0);

    if (frame == 3) {
      /* Impact breaks the jutting rock away. */
      set_bkg_tile_xy(12, 12, 0);
      wait_frames(5);
      if (intro_skip_requested) return;
    }
  }

  /* Landing is below the visible edge, as described by the Wiki. */
  set_bkg_tile_xy(11, 16, 12);
  set_bkg_tile_xy(12, 16, 12);
  wait_frames(35);
}

static void draw_newbie_screen(void) {
  uint8_t x;

  clear_scene();

  /* Newbie Screen 1: forest path, grassy clearing and distant mountains. */
  fill_colored_rect(0, 0, 20, 8, 14, 3);
  fill_colored_rect(0, 7, 20, 11, 13, 1);

  /* Distant mountain peaks and the low morning sun. */
  for (x = 3; x < 7; ++x) put_colored_tile(x, 5, 15, 6);
  for (x = 13; x < 17; ++x) put_colored_tile(x, 5, 15, 6);
  put_colored_tile(10, 3, 11, 3);
  put_colored_tile(11, 3, 11, 3);

  /* Large trees frame the clearing, as in the Wiki's Newbie image. */
  fill_colored_rect(0, 3, 2, 10, 16, 4);
  fill_colored_rect(1, 0, 3, 4, 17, 5);
  fill_colored_rect(5, 2, 1, 7, 16, 4);
  fill_colored_rect(4, 0, 3, 3, 17, 5);
  fill_colored_rect(17, 1, 2, 12, 16, 4);
  fill_colored_rect(16, 0, 4, 3, 17, 5);
  fill_colored_rect(12, 3, 1, 6, 16, 4);

  /* Winding brown dirt road. */
  fill_colored_rect(0, 10, 4, 3, 18, 2);
  fill_colored_rect(3, 9, 5, 3, 18, 2);
  fill_colored_rect(7, 8, 5, 3, 18, 2);
  fill_colored_rect(11, 9, 4, 3, 18, 2);
  fill_colored_rect(14, 10, 4, 3, 18, 2);
  fill_colored_rect(17, 12, 3, 3, 18, 2);

  /* Stones along the path and the two figures visible in the reference. */
  put_colored_tile(4, 14, 19, 6);
  put_colored_tile(6, 13, 19, 6);
  put_colored_tile(13, 13, 19, 6);
  put_colored_tile(15, 14, 19, 6);
  put_colored_tile(6, 9, 7, 7);
  put_colored_tile(6, 10, 7, 7);
  put_colored_tile(17, 11, 20, 7);
  put_str(17, 9, "!");
  VBK_REG = 1;
  set_bkg_tile_xy(17, 9, 7);
  VBK_REG = 0;
}

/*
 * Eight 8x8 player tiles: two walking frames for each facing direction.
 * Sprite palette: transparent, outline, blue clothing, skin/light detail.
 */
static const uint8_t player_tiles[] = {
  /* Down, frame 0 */
  0x3C,0x3C, 0x7E,0x42, 0x7E,0x5A, 0x3C,0x3C,
  0x18,0x18, 0x3C,0x3C, 0x24,0x24, 0x66,0x66,
  /* Down, frame 1 */
  0x3C,0x3C, 0x7E,0x42, 0x7E,0x5A, 0x3C,0x3C,
  0x3C,0x3C, 0x18,0x18, 0x66,0x66, 0x24,0x24,

  /* Up, frame 0 */
  0x3C,0x3C, 0x7E,0x7E, 0x5A,0x7E, 0x3C,0x3C,
  0x18,0x18, 0x3C,0x3C, 0x24,0x24, 0x66,0x66,
  /* Up, frame 1 */
  0x3C,0x3C, 0x7E,0x7E, 0x5A,0x7E, 0x3C,0x3C,
  0x3C,0x3C, 0x18,0x18, 0x66,0x66, 0x24,0x24,

  /* Left, frame 0 */
  0x3C,0x3C, 0x7E,0x42, 0x7E,0x42, 0x3C,0x3C,
  0x18,0x18, 0x3C,0x3C, 0x24,0x24, 0x66,0x66,
  /* Left, frame 1 */
  0x3C,0x3C, 0x7E,0x42, 0x7E,0x42, 0x3C,0x3C,
  0x3C,0x3C, 0x18,0x18, 0x66,0x66, 0x24,0x24,

  /* Right, frame 0 */
  0x3C,0x3C, 0x7E,0x42, 0x7E,0x42, 0x3C,0x3C,
  0x18,0x18, 0x3C,0x3C, 0x24,0x24, 0x66,0x66,
  /* Right, frame 1 */
  0x3C,0x3C, 0x7E,0x42, 0x7E,0x42, 0x3C,0x3C,
  0x3C,0x3C, 0x18,0x18, 0x66,0x66, 0x24,0x24
};

static const palette_color_t player_palette[4] = {
  RGB(0,0,0), RGB(25,20,13), RGB(8,15,27), RGB(29,25,18)
};

/* First Dogear quest state. */
static uint8_t jars_of_slime = 0;
static uint8_t jars_quest_state = 0; /* 0 unaccepted, 1 active, 2 ready, 3 claimed */
static uint16_t player_gold = 0;
static uint16_t player_exp = 0;
static uint8_t player_hp = 20;
static uint8_t player_mana = 100;
static uint8_t target_slime = 0; /* 0 = no target, 1-2 = selected Slime */
static uint8_t auto_attack_timer = 0;
static uint8_t enemy_attack_timer = 0;
static uint8_t decisive_strike_cooldown = 0;
static uint8_t previous_keys = 0;

static const uint8_t slime_sprite_tiles[] = {
  /* 8x8 slime: rounded green body, dark eyes and a bright centre. */
  0x00,0x00,
  0x3C,0x00,
  0x7E,0x42,
  0xFF,0xC3,
  0xFF,0xDB,
  0xFF,0xC3,
  0x7E,0x7E,
  0x3C,0x3C
};
static const palette_color_t slime_palette[4] = {
  RGB(0,0,0), RGB(2,12,4), RGB(8,25,9), RGB(19,31,16)
};

/* Two Newbie Slimes; defeated ones respawn after a short delay. */
static const uint8_t slime_x[2] = { 3, 5 };
static const uint8_t slime_y[2] = { 11, 12 };
static uint8_t slime_alive[2] = { 1, 1 };
static uint8_t slime_hp[2] = { 12, 12 };
static uint8_t slime_respawn[2] = { 0, 0 };

/* Coordinates are tile positions, not pixels. */
static uint8_t player_tile_x = 9;
static uint8_t player_tile_y = 10;
static uint8_t move_repeat = 0;
static uint8_t player_facing = 0; /* 0 down, 1 up, 2 left, 3 right */
static uint8_t player_walk_frame = 0;

/*
 * Newbie collision rules:
 * - The upper scenery (sky and distant mountains) is not walkable.
 * - Tree trunks and visible stones are solid.
 * - Grass and the dirt path are walkable.
 */
static uint8_t newbie_tile_blocked(uint8_t x, uint8_t y) {
  if (x >= SCREEN_W || y >= SCREEN_H) return 1;
  if (y < 7) return 1;

  /* Left tree trunks. */
  if (x <= 1 && y >= 7 && y <= 12) return 1;
  if (x == 5 && y >= 7 && y <= 8) return 1;

  /* Middle tree trunk. */
  if (x == 12 && y >= 7 && y <= 8) return 1;

  /* Right tree trunks. */
  if ((x == 17 || x == 18) && y >= 7 && y <= 12) return 1;

  /* Stones placed beside the path. */
  if ((x == 4 && y == 14) ||
      (x == 6 && y == 13) ||
      (x == 13 && y == 13) ||
      (x == 15 && y == 14)) return 1;

  /* Living Slimes occupy their map tiles. */
  if (slime_alive[0] && x == slime_x[0] && y == slime_y[0]) return 1;
  if (slime_alive[1] && x == slime_x[1] && y == slime_y[1]) return 1;

  return 0;
}

static void draw_player(void) {
  set_sprite_tile(0, (player_facing * 2) + player_walk_frame);
  move_sprite(0, (player_tile_x * 8) + 8, (player_tile_y * 8) + 16);
}

static uint8_t dogear_is_adjacent(void) {
  if (player_tile_x == 16 && player_tile_y == 11) return 1;
  if (player_tile_x == 18 && player_tile_y == 11) return 1;
  if (player_tile_x == 17 && player_tile_y == 10) return 1;
  if (player_tile_x == 17 && player_tile_y == 12) return 1;
  return 0;
}

static void wait_for_a_release(void) {
  while (joypad() & J_A) wait_vbl_done();
}

static void show_dogear_dialogue(void) {
  clear_caption();
  put_str(1, 13, "Dogear");

  if (jars_quest_state == 0) {
    put_str(1, 14, "Jars of Slime");
    put_str(1, 15, "Bring me 8 jars!");
    put_str(1, 16, "A: Accept");
    put_str(1, 17, "B: Leave");
    wait_for_a_release();
    while (1) {
      uint8_t choice = joypad();
      if (choice & J_A) {
        jars_quest_state = 1;
        wait_for_a_release();
        break;
      }
      if (choice & J_B) {
        wait_for_a_release();
        break;
      }
      wait_vbl_done();
    }
  } else if (jars_quest_state == 1) {
    put_str(1, 14, "Jars of Slime");
    put_str(1, 15, "Collected:");
    put_char(11, 15, (char)('0' + jars_of_slime));
    put_str(13, 15, "/8");
    put_str(1, 17, "A: Close");
    wait_for_a_release();
    while (!(joypad() & J_A)) wait_vbl_done();
    wait_for_a_release();
  } else if (jars_quest_state == 2) {
    put_str(1, 14, "That's the lot!");
    put_str(1, 15, "50 Gold / 50 XP");
    put_str(1, 17, "A: Claim");
    wait_for_a_release();
    while (!(joypad() & J_A)) wait_vbl_done();
    wait_for_a_release();
    player_gold += 50;
    player_exp += 50;
    jars_quest_state = 3;
  } else {
    put_str(1, 14, "Thanks, Hero!");
    put_str(1, 15, "Quest complete.");
    put_str(1, 17, "A: Close");
    wait_for_a_release();
    while (!(joypad() & J_A)) wait_vbl_done();
    wait_for_a_release();
  }

  clear_caption();
}

static void draw_slimes(void) {
  uint8_t i;
  for (i = 0; i < 2; ++i) {
    if (slime_alive[i]) {
      set_sprite_tile((uint8_t)(i + 1), 8);
      set_sprite_prop((uint8_t)(i + 1), 1);
      move_sprite((uint8_t)(i + 1),
                  (slime_x[i] * 8) + 8, (slime_y[i] * 8) + 16);
    } else {
      move_sprite((uint8_t)(i + 1), 0, 0);
    }
  }
}

static void update_slime_respawns(void) {
  uint8_t i;
  for (i = 0; i < 2; ++i) {
    if (!slime_alive[i] && slime_respawn[i] > 0) {
      --slime_respawn[i];
      if (slime_respawn[i] == 0) {
        slime_alive[i] = 1;
        slime_hp[i] = 12;
      }
    }
  }
  draw_slimes();
}

static uint8_t adjacent_slime(void) {
  uint8_t i;
  for (i = 0; i < 2; ++i) {
    if (slime_alive[i]) {
      uint8_t dx = (player_tile_x > slime_x[i]) ?
        (uint8_t)(player_tile_x - slime_x[i]) :
        (uint8_t)(slime_x[i] - player_tile_x);
      uint8_t dy = (player_tile_y > slime_y[i]) ?
        (uint8_t)(player_tile_y - slime_y[i]) :
        (uint8_t)(slime_y[i] - player_tile_y);
      if ((dx == 1 && dy == 0) || (dx == 0 && dy == 1)) return (uint8_t)(i + 1);
    }
  }
  return 0;
}

/*
 * AQW-style non-blocking combat.
 * The current test profile is Warrior: Auto Attack (2s) and
 * Decisive Strike (20 mana, 2s cooldown, 150% weapon damage).
 * Combat continues in the map; the player can move away to disengage.
 */
static uint8_t player_is_adjacent_to(uint8_t index) {
  uint8_t dx = (player_tile_x > slime_x[index]) ?
    (uint8_t)(player_tile_x - slime_x[index]) :
    (uint8_t)(slime_x[index] - player_tile_x);
  uint8_t dy = (player_tile_y > slime_y[index]) ?
    (uint8_t)(player_tile_y - slime_y[index]) :
    (uint8_t)(slime_y[index] - player_tile_y);
  return (uint8_t)(((dx == 1 && dy == 0) || (dx == 0 && dy == 1)) &&
                   slime_alive[index]);
}

static void update_combat_hud(void) {
  uint8_t index;
  if (!target_slime) return;
  index = (uint8_t)(target_slime - 1);
  put_str(0, 13, "TARGET: SLIME       ");
  put_str(0, 14, "Hero HP:             ");
  put_char(9, 14, (char)('0' + (player_hp / 100)));
  put_char(10, 14, (char)('0' + ((player_hp / 10) % 10)));
  put_char(11, 14, (char)('0' + (player_hp % 10)));
  put_str(0, 15, "Mana:                ");
  put_char(6, 15, (char)('0' + (player_mana / 100)));
  put_char(7, 15, (char)('0' + ((player_mana / 10) % 10)));
  put_char(8, 15, (char)('0' + (player_mana % 10)));
  put_str(0, 16, "Slime HP:             ");
  put_char(10, 16, (char)('0' + (slime_hp[index] / 10)));
  put_char(11, 16, (char)('0' + (slime_hp[index] % 10)));
  put_str(0, 17, "A: Attack  B: Skill ");
}

static void damage_target(uint8_t damage) {
  uint8_t index;
  if (!target_slime) return;
  index = (uint8_t)(target_slime - 1);
  if (damage >= slime_hp[index]) slime_hp[index] = 0;
  else slime_hp[index] = (uint8_t)(slime_hp[index] - damage);

  /* Warrior-style mana return on dealing damage; amount is a GBC balance value. */
  if (player_mana <= 95) player_mana += 5;
  else player_mana = 100;

  if (slime_hp[index] == 0) {
    slime_alive[index] = 0;
    slime_respawn[index] = 90;
    target_slime = 0;
    auto_attack_timer = 0;
    enemy_attack_timer = 0;

    if (jars_quest_state == 1 && jars_of_slime < 8) {
      ++jars_of_slime;
      if (jars_of_slime == 8) jars_quest_state = 2;
      clear_caption();
      put_str(1, 14, "Jar of Slime!");
      put_str(1, 15, "Collected:");
      put_char(11, 15, (char)('0' + jars_of_slime));
      put_str(13, 15, "/8");
    } else {
      clear_caption();
      put_str(1, 14, "Slime defeated!");
    }
  }
}

static void update_combat(uint8_t pressed) {
  uint8_t index;
  if (decisive_strike_cooldown) --decisive_strike_cooldown;

  if (pressed & (J_A | J_B)) {
    uint8_t nearby = adjacent_slime();
    if (nearby) {
      /* A selects the adjacent enemy; selection immediately begins combat. */
      if (target_slime != nearby) {
        target_slime = nearby;
        enemy_attack_timer = 0;
        clear_caption();
      }
      if (pressed & J_A) auto_attack_timer = 119;
    }
  }

  if (!target_slime) return;
  index = (uint8_t)(target_slime - 1);
  if (!slime_alive[index]) {
    target_slime = 0;
    clear_caption();
    return;
  }

  if (player_is_adjacent_to(index)) {
    /* First basic attack is immediate; later attacks follow the cooldown. */
    if (++auto_attack_timer >= 120) {
      auto_attack_timer = 0;
      damage_target(4);
      if (!target_slime) return;
    }

    /* Warrior Decisive Strike: 150% damage, 20 mana, 2-second cooldown. */
    if ((pressed & J_B) && player_mana >= 20 &&
        decisive_strike_cooldown == 0) {
      player_mana -= 20;
      decisive_strike_cooldown = 120;
      damage_target(6);
      if (!target_slime) return;
    }

    if (++enemy_attack_timer >= 45) {
      enemy_attack_timer = 0;
      if (player_hp > 2) player_hp -= 2;
      else player_hp = 0;

      /* Visible feedback confirms that the monster is attacking back. */
      put_str(1, 12, "Slime hits you! -2");

      /* Mana recovery is a GBC balance adaptation. */
      if (player_mana <= 95) player_mana += 5;
      else player_mana = 100;

      if (player_hp == 0) {
        player_hp = 20;
        target_slime = 0;
        auto_attack_timer = 0;
        enemy_attack_timer = 0;
        clear_caption();
        put_str(1, 14, "You were defeated.");
      }
    }
  } else {
    /* Keep target selected while out of range; show that it is out of reach. */
    auto_attack_timer = 0;
    enemy_attack_timer = 0;
    put_str(0, 17, "Target out of range ");
  }

  update_combat_hud();
}

static void run_newbie_controls(void) {
  uint8_t keys;
  uint8_t pressed;
  uint8_t next_x;
  uint8_t next_y;
  uint8_t direction_held;
  uint8_t moved;

  while (1) {
    keys = joypad();
    pressed = (uint8_t)(keys & (uint8_t)~previous_keys);

    update_slime_respawns();
    update_combat(pressed);

    if ((pressed & J_A) && dogear_is_adjacent() && !target_slime) {
      show_dogear_dialogue();
      draw_player();
      previous_keys = joypad();
      wait_vbl_done();
      continue;
    }

    direction_held = keys & (J_LEFT | J_RIGHT | J_UP | J_DOWN);

    if (!direction_held) {
      move_repeat = 0;
      player_walk_frame = 0;
    } else if (move_repeat == 0) {
      next_x = player_tile_x;
      next_y = player_tile_y;
      moved = 0;

      /* One tile per movement step; opposing inputs resolve in this order. */
      if (keys & J_LEFT) {
        player_facing = 2;
        if (next_x > 0) --next_x;
      } else if (keys & J_RIGHT) {
        player_facing = 3;
        if (next_x < SCREEN_W - 1) ++next_x;
      } else if (keys & J_UP) {
        player_facing = 1;
        if (next_y > 7) --next_y;
      } else if (keys & J_DOWN) {
        player_facing = 0;
        if (next_y < SCREEN_H - 1) ++next_y;
      }

      if (!newbie_tile_blocked(next_x, next_y) &&
          (next_x != player_tile_x || next_y != player_tile_y)) {
        player_tile_x = next_x;
        player_tile_y = next_y;
        moved = 1;
      }

      player_walk_frame = moved ? (uint8_t)(1 - player_walk_frame) : 0;
      move_repeat = 8;
    } else {
      --move_repeat;
    }

    draw_player();
    previous_keys = keys;
    wait_vbl_done();
  }
}

static void transition_to_newbie(void) {
  draw_newbie_screen();
  set_sprite_data(0, 8, player_tiles);
  set_sprite_data(8, 1, slime_sprite_tiles);
  set_sprite_palette(0, 1, player_palette);
  set_sprite_palette(1, 1, slime_palette);
  SHOW_SPRITES;
  draw_player();
  draw_slimes();
  clear_caption();
}

void main(void) {
  DISPLAY_OFF;

  BGP_REG = 0xE4;
  OBP0_REG = OBP1_REG = 0xE4;

  set_bkg_data(0, 21, scene_tiles);
  set_bkg_palette(0, 8, gbc_palettes);
  font_init();

  SHOW_BKG;
  DISPLAY_ON;

  draw_opening_scene();
  show_first_narration();
  if (intro_skip_requested) goto intro_done;

  show_second_narration();
  if (intro_skip_requested) goto intro_done;

  /* Lightning flashes as the Hero raises their left arm. */
  draw_hero(9, 7, 8);
  set_bkg_tile_xy(10, 4, 9);
  wait_frames(5);
  if (intro_skip_requested) goto intro_done;
  set_bkg_tile_xy(10, 4, 0);
  wait_frames(5);
  if (intro_skip_requested) goto intro_done;
  set_bkg_tile_xy(10, 4, 9);
  wait_frames(5);
  if (intro_skip_requested) goto intro_done;
  set_bkg_tile_xy(10, 4, 0);
  wait_frames(25);
  if (intro_skip_requested) goto intro_done;

  show_title();
  if (intro_skip_requested) goto intro_done;
  animate_fall();

intro_done:
  transition_to_newbie();
  run_newbie_controls();
}
