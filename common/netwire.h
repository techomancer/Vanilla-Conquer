#ifndef COMMON_NETWIRE_H
#define COMMON_NETWIRE_H

/*
** Network wire format helpers.
**
** The games send their packet structs (events, lobby packets) as raw bytes.
** The wire format is therefore the layout those structs have in the PC builds
** (x86, little endian, #pragma pack(1), 1 byte enums where the enum has a
** char base type, gcc/MSVC little endian bitfield allocation). Builds whose
** in-memory layout differs (big endian hosts, compilers without enum base
** types like MIPSpro) convert at the network boundary instead of sending
** their structs as they are.
**
** Each wire struct has one visitor, Xfer_<Name>(IO& io, ...), naming every
** field with its PC wire offset and size. The same visitor writes
** (NetWireWriter), reads (NetWireReader) or prints (NetWireDumper, for
** tests) a struct:
**
**     NW(io, offset, size, is_signed, field)    integer or enum field
**     NW_BITS(io, bit, width, field)            bitfield; bit = offset * 8 + bit
**                                               counted from the LSB (little endian)
**     NW_BYTES(io, offset, size, array)         byte array (strings)
*/

#include <string.h>
#include <stdio.h>

class NetWireWriter
{
public:
    enum
    {
        IsReading = 0
    };

    NetWireWriter(void* buf)
        : Buf((unsigned char*)buf)
    {
    }

    void Field(int off, int size, bool, long& value, const char*)
    {
        unsigned long v = (unsigned long)value;
        for (int i = 0; i < size; i++) {
            Buf[off + i] = (unsigned char)(v >> (8 * i));
        }
    }

    void Bits(int bit, int width, unsigned& value, const char*)
    {
        for (int i = 0; i < width; i++, bit++) {
            unsigned char mask = (unsigned char)(1 << (bit & 7));
            if ((value >> i) & 1) {
                Buf[bit >> 3] |= mask;
            } else {
                Buf[bit >> 3] &= (unsigned char)~mask;
            }
        }
    }

    void Bytes(int off, int size, void* data, const char*)
    {
        memcpy(Buf + off, data, size);
    }

private:
    unsigned char* Buf;
};

class NetWireReader
{
public:
    enum
    {
        IsReading = 1
    };

    NetWireReader(const void* buf)
        : Buf((const unsigned char*)buf)
    {
    }

    void Field(int off, int size, bool is_signed, long& value, const char*)
    {
        unsigned long v = 0;
        for (int i = 0; i < size; i++) {
            v |= (unsigned long)Buf[off + i] << (8 * i);
        }
        if (is_signed && size < 4 && (v & (1UL << (8 * size - 1)))) {
            v |= ~0UL << (8 * size);
        }
        value = (long)v;
    }

    void Bits(int bit, int width, unsigned& value, const char*)
    {
        value = 0;
        for (int i = 0; i < width; i++, bit++) {
            if (Buf[bit >> 3] & (1 << (bit & 7))) {
                value |= 1U << i;
            }
        }
    }

    void Bytes(int off, int size, void* data, const char*)
    {
        memcpy(data, Buf + off, size);
    }

private:
    const unsigned char* Buf;
};

/*
** Prints every field (name=value), for comparing what two builds decode
** from the same wire bytes.
*/
class NetWireDumper
{
public:
    enum
    {
        IsReading = 0
    };

    NetWireDumper(FILE* fp)
        : Fp(fp)
    {
    }

    void Field(int off, int size, bool, long& value, const char* name)
    {
        unsigned long v = (unsigned long)value;
        if (size < 4) {
            v &= (1UL << (8 * size)) - 1;
        }
        fprintf(Fp, "  %3d:%d %s=0x%lx\n", off, size, name, v & 0xFFFFFFFFUL);
    }

    void Bits(int bit, int width, unsigned& value, const char* name)
    {
        fprintf(Fp, "  %3d.%d:%d %s=%u\n", bit >> 3, bit & 7, width, name, value);
    }

    void Bytes(int off, int size, void* data, const char* name)
    {
        fprintf(Fp, "  %3d:%d %s=", off, size, name);
        for (int i = 0; i < size; i++) {
            fprintf(Fp, "%02x", ((unsigned char*)data)[i]);
        }
        fprintf(Fp, "\n");
    }

private:
    FILE* Fp;
};

/*
** Fields are copied to a local and back: no pointers or references to struct
** members, which may be misaligned in the packed structs (MIPSpro only
** handles misaligned packed members when they are accessed directly).
*/
template <class T> inline T Net_Wire_Cast(T, long value)
{
    return (T)value;
}

#define NW(io, off, size, is_signed, field)                                                                            \
    do {                                                                                                               \
        long nw_value_ = (long)(field);                                                                                \
        (io).Field((off), (size), (is_signed), nw_value_, #field);                                                     \
        if ((io).IsReading) {                                                                                          \
            (field) = Net_Wire_Cast((field), nw_value_);                                                               \
        }                                                                                                              \
    } while (0)

#define NW_BITS(io, bit, width, field)                                                                                 \
    do {                                                                                                               \
        unsigned nw_value_ = (unsigned)(field);                                                                        \
        (io).Bits((bit), (width), nw_value_, #field);                                                                  \
        if ((io).IsReading) {                                                                                          \
            (field) = nw_value_;                                                                                       \
        }                                                                                                              \
    } while (0)

#define NW_BYTES(io, off, size, array) (io).Bytes((off), (size), (void*)(array), #array)

#endif
