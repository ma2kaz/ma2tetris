
//{{BLOCK(logo)

//======================================================================
//
//	logo, 80x24@4, 
//	+ palette 256 entries, not compressed
//	+ 29 tiles (t|f reduced) not compressed
//	+ regular map (flat), not compressed, 10x3 
//	Total size: 512 + 928 + 60 = 1500
//
//	Time-stamp: 2026-05-27, 21:25:23
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_LOGO_H
#define GRIT_LOGO_H

#define logoTilesLen 928
extern const unsigned int logoTiles[232];

#define logoMapLen 60
extern const unsigned short logoMap[30];

#define logoPalLen 512
extern const unsigned short logoPal[256];

#endif // GRIT_LOGO_H

//}}BLOCK(logo)
