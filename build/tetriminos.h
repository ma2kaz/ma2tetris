
//{{BLOCK(tetriminos)

//======================================================================
//
//	tetriminos, 64x8@4, 
//	+ palette 16 entries, not compressed
//	+ 9 tiles (t|f reduced) not compressed
//	+ regular map (flat), not compressed, 8x1 
//	Total size: 32 + 288 + 16 = 336
//
//	Time-stamp: 2026-05-27, 21:25:25
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_TETRIMINOS_H
#define GRIT_TETRIMINOS_H

#define tetriminosTilesLen 288
extern const unsigned int tetriminosTiles[72];

#define tetriminosMapLen 16
extern const unsigned short tetriminosMap[8];

#define tetriminosPalLen 32
extern const unsigned short tetriminosPal[16];

#endif // GRIT_TETRIMINOS_H

//}}BLOCK(tetriminos)
