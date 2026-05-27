
//{{BLOCK(tabletop)

//======================================================================
//
//	tabletop, 128x8@4, 
//	+ palette 16 entries, not compressed
//	+ 12 tiles (t|f reduced) not compressed
//	+ regular map (flat), not compressed, 16x1 
//	Total size: 32 + 384 + 32 = 448
//
//	Time-stamp: 2026-05-27, 21:34:24
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_TABLETOP_H
#define GRIT_TABLETOP_H

#define tabletopTilesLen 384
extern const unsigned int tabletopTiles[96];

#define tabletopMapLen 32
extern const unsigned short tabletopMap[16];

#define tabletopPalLen 32
extern const unsigned short tabletopPal[16];

#endif // GRIT_TABLETOP_H

//}}BLOCK(tabletop)
