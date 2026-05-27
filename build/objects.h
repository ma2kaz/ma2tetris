
//{{BLOCK(objects)

//======================================================================
//
//	objects, 256x8@4, 
//	+ palette 16 entries, not compressed
//	+ 20 tiles (t|f reduced) not compressed
//	+ regular map (flat), not compressed, 32x1 
//	Total size: 32 + 640 + 64 = 736
//
//	Time-stamp: 2026-05-27, 21:34:24
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_OBJECTS_H
#define GRIT_OBJECTS_H

#define objectsTilesLen 640
extern const unsigned int objectsTiles[160];

#define objectsMapLen 64
extern const unsigned short objectsMap[32];

#define objectsPalLen 32
extern const unsigned short objectsPal[16];

#endif // GRIT_OBJECTS_H

//}}BLOCK(objects)
