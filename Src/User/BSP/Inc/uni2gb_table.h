
#include "stdint.h"
typedef struct {
    uint16_t unicode;
    uint16_t gb2312;
} Uni2GB_t;

extern const Uni2GB_t uni2gb_table[];
extern const uint16_t uni2gb_count;