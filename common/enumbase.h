#ifndef ENUMBASE_H
#define ENUMBASE_H

/*
** ENUM_BASE(type) declares an enum's underlying type where the compiler
** supports it (C++11). SGI MIPSpro 7.4 is a C++98 compiler without fixed
** enum bases, so there the enums stay plain (int sized) enums. Enum
** semantics are unchanged; only sizeof() of the enum differs.
*/
#if defined(__sgi) && !defined(__GNUC__) && !defined(__clang__)
#define ENUM_BASE(type)
/* Enums are int sized: code that overlays enums on other data must know. */
#define ENUM_BASE_UNSUPPORTED 1
/* No anonymous structs (a C11 / compiler extension) either. Note: with int
** sized enums the network packet layouts differ from other builds, so these
** builds only play multiplayer with each other. */
#define NO_ANONYMOUS_STRUCTS 1
/* MIPSpro bug: in a #pragma pack(1) struct, array[i].bitfield is read with an
** aligned lw when the bitfield's offset is 4-aligned, so it faults (SIGBUS)
** when sizeof(struct) is not a multiple of 4 and i is odd. Plain members and
** access through pointers are fine. Packed structs with bitfields that end up
** in arrays are padded with MIPSPRO_PAD(n) to a multiple of 4 and checked by
** MIPSPRO_CHECK_PACKED_SIZE(type). */
#define MIPSPRO_PAD(n) char MipsproPad[n];
#define MIPSPRO_CHECK_PACKED_SIZE(type) typedef char type##_size_must_be_multiple_of_4[(sizeof(type) % 4) == 0 ? 1 : -1];
#else
#define ENUM_BASE(type) : type
#define MIPSPRO_PAD(n)
#define MIPSPRO_CHECK_PACKED_SIZE(type)
#endif

#endif
