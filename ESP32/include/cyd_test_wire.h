#ifndef DOOMRPG_CYD_TEST_WIRE_H
#define DOOMRPG_CYD_TEST_WIRE_H
// Only the compact literal is emitted to the ELF. The historical literal
// stays in source for exact inversion and format/coverage review.
// The original printf arguments and all hardware checks remain untouched.
#define CYD_TEST_WIRE(legacy,wire) wire
#endif
