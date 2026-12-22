/* Support file of fn_1_13F7F8.json: the model of the USA member that the PAL link takes when no PAL file defines lbl_1_data_414D8.
   lbl_1_data_414D8 is weak (a strong definition in the harness text replaces it, as the PAL link replaces the USA fallback member) and
   is followed by another object, as in the port's link: the 20 USA rows of six pointers, then a word whose value is the one the
   port reported at the fault (0x3f80000000643125, the 1.0f next to a pointer-width value). The USA-named strings are USA's bytes. */
#include <stdint.h>
char lbl_1_data_4120C[] = "Controller %d is disconnected\n";
char lbl_1_data_4122C[] = "";
char lbl_1_data_41230[] = "\203R\203\223\203g\203\215\201[\203\211%d\202\252\202\312\202\257\202\304\202\242\202\334\202\267\n\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g%d\202\311\202\263\202\265\202\304\202\255\202\276\202\263\202\242";
char lbl_1_data_41274[] = "Please set up your machine. ";
char lbl_1_data_41294[] = "\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276\202\263\202\242\201B";
char lbl_1_data_412B8[] = "Press the Control Stick Left or Right to select Machine Settings.";
char lbl_1_data_412FC[] = "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\202\314\215\266\211E\202\305\201A\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276\202\263\202\242\201B";
char lbl_1_data_41340[] = " Enter";
char lbl_1_data_41348[] = " \214\210\222\350";
char lbl_1_data_41350[] = " Cancel";
char lbl_1_data_41358[] = " \203L\203\203\203\223\203Z\203\213";
char lbl_1_data_41364[] = " Change Color";
char lbl_1_data_41374[] = " \220F\221\326\202\246";
char lbl_1_data_4137C[] = " Return ";
char lbl_1_data_41388[] = " \226\337\202\351";
char lbl_1_data_41390[] = " Delete ";
char lbl_1_data_4139C[] = " \217\301\202\267";
char lbl_1_data_413A4[] = " Load Ghost";
char lbl_1_data_413B0[] = " \203S\201[\203X\203g\203\215\201[\203h";
char lbl_1_data_413C0[] = " Select Ghost";
char lbl_1_data_413D0[] = " \203S\201[\203X\203g\221I\221\360";
char lbl_1_data_413E0[] = " Pen size";
char lbl_1_data_413EC[] = " \203y\203\223\203T\203C\203Y";
char lbl_1_data_413F8[] = " Rotate";
char lbl_1_data_41400[] = " \211\361\223]";
char lbl_1_data_41408[] = " Invert";
char lbl_1_data_41410[] = " \224\275\223]";
char lbl_1_data_41418[] = " Help";
char lbl_1_data_41420[] = " \203w\203\213\203v";
char lbl_1_data_41428[] = " Save";
char lbl_1_data_41430[] = " \203Z\201[\203u";
char lbl_1_data_41438[] = " Load Garage";
char lbl_1_data_41448[] = " \203K\203\214\201[\203W\203\215\201[\203h";
char lbl_1_data_41458[] = " Select slot";
char lbl_1_data_41468[] = " \203X\203\215\203b\203g\221I\221\360";
char lbl_1_data_41478[] = " Peel off ";
char lbl_1_data_41484[] = " \202\315\202\252\202\267";
char lbl_1_data_4148C[] = " Difficulty\201F";
char lbl_1_data_4149C[] = " \223\357\210\325\223x\201F";
char lbl_1_data_414A8[] = "The Next Course is %s.";
char lbl_1_data_414C0[] = "\216\237\202\314\203R\201[\203X\202\315%s\202\305\202\267\201B";
struct fzgx_usa_414D8 { const char *cell[120]; uint64_t next; };
struct fzgx_usa_414D8 lbl_1_data_414D8 __attribute__((weak)) = {
    {
        lbl_1_data_4120C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41230,
        lbl_1_data_41274, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41294,
        lbl_1_data_412B8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_412FC,
        lbl_1_data_41340, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41348,
        lbl_1_data_41350, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41358,
        lbl_1_data_41364, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41374,
        lbl_1_data_4137C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41388,
        lbl_1_data_41390, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4139C,
        lbl_1_data_413A4, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_413B0,
        lbl_1_data_413C0, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_413D0,
        lbl_1_data_413E0, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_413EC,
        lbl_1_data_413F8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41400,
        lbl_1_data_41408, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41410,
        lbl_1_data_41418, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41420,
        lbl_1_data_41428, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41430,
        lbl_1_data_41438, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41448,
        lbl_1_data_41458, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41468,
        lbl_1_data_41478, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41484,
        lbl_1_data_4148C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4149C,
        lbl_1_data_414A8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_414C0,
    },
    0x3f80000000643125ULL
};
