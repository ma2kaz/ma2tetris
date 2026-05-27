
//{{BLOCK(title)

//======================================================================
//
//	title, 240x128@4, 
//	+ palette 256 entries, not compressed
//	+ 88 tiles (t|f reduced) not compressed
//	+ regular map (flat), not compressed, 30x16 
//	Total size: 512 + 2816 + 960 = 4288
//
//	Time-stamp: 2026-05-27, 21:25:25
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_TITLE_H
#define GRIT_TITLE_H

#define titleTilesLen 2816
extern const unsigned int titleTiles[704];

#define titleMapLen 960
extern const unsigned short titleMap[480];

#define titlePalLen 512
extern const unsigned short titlePal[256];

#endif // GRIT_TITLE_H

//}}BLOCK(title)
