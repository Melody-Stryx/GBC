/*
 * AQWorlds GBC demake - opening cinematic prototype.
 *
 * Source for story order and wording:
 * https://aqwwiki.wikidot.com/legend-foretold
 *
 * The Wiki documents the scene beats, but not exact frame timings or
 * pixel artwork. Timing and the monochrome pixel-art treatment below
 * are implementation choices, not claims about the original Flash scene.
 */

#include <stdint.h>
#include "gb/types.h"
#include "gb/hardware.h"
#include "gb/gb.h"
#include "gbtext.h"

#define SCREEN_W 20
#define SCREEN_H 18

/* Custom background tiles 0-12. Text font starts at tile 0x20. */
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
  0x7E,0x00, 0xFF,0x00, 0x7E,0x00, 0x00,0x00
};

static void wait_frames(uint8_t frames) {
  while (frames--) wait_vbl_done();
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
  put_str(0, 13, "                    ");
  put_str(0, 14, "                    ");
  put_str(0, 15, "                    ");
  put_str(0, 16, "                    ");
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
    set_bkg_tile_xy(x, y, 0);

    if (frame == 3) {
      /* Impact breaks the jutting rock away. */
      set_bkg_tile_xy(12, 12, 0);
      wait_frames(5);
    }
  }

  /* Landing is below the visible edge, as described by the Wiki. */
  set_bkg_tile_xy(11, 16, 12);
  set_bkg_tile_xy(12, 16, 12);
  wait_frames(35);
}

void main(void) {
  DISPLAY_OFF;

  BGP_REG = 0xE4;
  OBP0_REG = OBP1_REG = 0xE4;

  set_bkg_data(0, 13, scene_tiles);
  font_init();

  SHOW_BKG;
  DISPLAY_ON;

  draw_opening_scene();
  show_first_narration();
  show_second_narration();

  /* Lightning flashes as the Hero raises their left arm. */
  draw_hero(9, 7, 8);
  set_bkg_tile_xy(10, 4, 9);
  wait_frames(5);
  set_bkg_tile_xy(10, 4, 0);
  wait_frames(5);
  set_bkg_tile_xy(10, 4, 9);
  wait_frames(5);
  set_bkg_tile_xy(10, 4, 0);
  wait_frames(25);

  show_title();
  animate_fall();

  /* Prototype ends on the aftermath; Newbie is the next map milestone. */
  while (1) wait_vbl_done();
}
