#include "types.h"

/*
 * Destructor of PictureIcon (include/game/PictureIcon.h, a plain struct there with a hand-written
 * vptr). Declared here as the polymorphic class it was: defining the virtual destructor (the key
 * function) emits D1/D0 and the vtable at 0x02174738.
 */
class PictureIcon {
public:
    virtual ~PictureIcon();
};

// 0x02001fcc
PictureIcon::~PictureIcon() {
}
