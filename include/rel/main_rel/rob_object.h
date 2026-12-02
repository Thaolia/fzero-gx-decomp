#ifndef REL_MAIN_REL_ROB_OBJECT_H
#define REL_MAIN_REL_ROB_OBJECT_H

/* The Rob object (retail size 0x4E0): its members are defined in rob.c, the only file that
 * reads them. Other files pass it by pointer only. */
typedef struct Fn8E7D0Car Fn8E7D0Car;
/* one 0x20-byte model slot of the object: six at 0x148, twenty accessory slots at 0x208 */
typedef struct Fn8E7D0Part Fn8E7D0Part;

#endif
