#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include <stdint.h>
#include <string.h>
#include "esp_native_process_rng_owner.h"
_Static_assert(sizeof(Random_t)==132U,"historical RNG ABI");
int CydTestPickupBlink_rngBytes(uint8_t* out,unsigned size){
    const Random_t* rng=EspNativeProcessRng_live();
    if(!out||!rng||size!=sizeof(*rng))return 0;
    memcpy(out,rng,size);
    return 1;
}
#endif
