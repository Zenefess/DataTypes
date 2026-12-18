/****************************************************************
 * File: 24-bit integers.h                  Created: 2024/05/13 *
 *                                    Last modified: 2026/12/18 *
 *                                                              *
 * Desc: Both signed & unsigned data types.                     *
 *                                                              *
 * MIT license                 Copyright (c) David William Bull *
 ****************************************************************/
#pragma once

#define _24BIT_INTEGERS_

// 24-bit unsigned integer
struct ui24 {
#ifndef _COMMON_TYPES_
   typedef const bool cbool;
   typedef void *ptr;
   typedef __int8  si8;  typedef const si8  csi8;
   typedef __int16 si16; typedef const si16 csi16;
   typedef __int32 si32; typedef const si32 csi32;
   typedef __int64 si64; typedef const si64 csi64;
   typedef float   fl32; typedef const fl32 cfl32;
   typedef double  fl64; typedef const fl64 cfl64;
   typedef unsigned __int8  ui8;  typedef const ui8  cui8;
   typedef unsigned __int16 ui16; typedef const ui16 cui16;
   typedef unsigned __int32 ui32; typedef const ui32 cui32;
   typedef unsigned __int64 ui64; typedef const ui64 cui64;
#endif
   typedef const ui24 cui24; typedef ui8 (&ui8_3)[3]; typedef const ui8 (&cui8_3)[3];

   ui8 data[3];

   ui24(void) = default;
   ui24(cui8 value) { data[0] = value; (ui16 &)data[1] = 0; }
   ui24(csi8 value) { data[0] = value; (ui16 &)data[1] = (value & 0x080) ? 0x0FFFF : 0; }
   ui24(cui16 value) { (ui16 &)data = (ui16 &)value; data[2] = 0; }
   ui24(csi16 value) { (ui16 &)data = (ui16 &)value; data[2] = (value & 0x08000) ? 0x0FF : 0; }
   ui24(cui8_3 value) { (ui16 &)data = (ui16 &)value[0]; data[2] = value[2]; }
   ui24(cui32 value) { (ui16 &)data = (ui16 &)value; data[2] = ui8(value >> 16); }
   ui24(csi32 value) { (ui16 &)data = (ui16 &)value; data[2] = ui8(value >> 16); }
   ui24(cfl32 value) { cui32 temp = (ui32)value; (ui16 &)data = (ui16 &)temp; data[2] = ui8(temp >> 16); }
   ui24(cfl64 value) { cui32 temp = (ui32)value; (ui16 &)data = (cui16 &)temp; data[2] = ui8(temp >> 16); }

   // Value of the 3 bytes, zero-extended (never reads outside the object)
   inline cui32 Get(void) const { return ui32((cui16 &)data) | (ui32(data[2]) << 16); }

   operator cbool(void) const { return Get() != 0; }
   operator cui8(void) const { return (ui8 &)data; }
   operator csi8(void) const { return (si8 &)data; }
   operator cui16(void) const { return (ui16 &)data; }
   operator csi16(void) const { return (si16 &)data; }
   operator cui8_3(void) const { return data; }
   operator cui32(void) const { return Get(); }
   operator csi32(void) const { return si32(Get()); }
   operator cui64(void) const { return ui64(Get()); }
   operator csi64(void) const { return si64(Get()); }
   operator cfl32(void) const { return fl32(Get()); }
   operator cfl64(void) const { return fl64(Get()); }

   inline cui24 &operator()(void) const { return *this; }
   inline cui24 operator~(void) const { return ui24(Get() ^ 0x0FFFFFFu); }
   inline cui24 operator-(void) const { return ui24(0u - Get()); }

   inline cui24 operator++(void) { ((ui16 &)data)++; data[2] += ((ui16 &)data == 0); return *this; }
   inline cui24 operator++(int) { cui24 temp = data; ((ui16 &)data)++; data[2] += ((ui16 &)data == 0); return temp; }
   inline cui24 operator--(void) { ((ui16 &)data)--; data[2] -= ((ui16 &)data == 0x0FFFF); return *this; }
   inline cui24 operator--(int) { cui24 temp = data; ((ui16 &)data)--; data[2] -= ((ui16 &)data == 0x0FFFF); return temp; }

   // Results wrap to 24 bits; shifts by 24 or more give 0
   inline cbool operator==(cui24 &value) const { return Get() == value.Get(); }
   inline cbool operator!=(cui24 &value) const { return Get() != value.Get(); }
   inline cbool operator<(cui24 &value) const { return Get() < value.Get(); }
   inline cbool operator>(cui24 &value) const { return Get() > value.Get(); }
   inline cbool operator<=(cui24 &value) const { return Get() <= value.Get(); }
   inline cbool operator>=(cui24 &value) const { return Get() >= value.Get(); }
   inline cbool operator||(cui24 &value) const { return Get() || value.Get(); }
   inline cbool operator&&(cui24 &value) const { return Get() && value.Get(); }
   inline cui24 operator+(cui24 &value) const { return ui24(Get() + value.Get()); };
   inline cui24 operator-(cui24 &value) const { return ui24(Get() - value.Get()); };
   inline cui24 operator*(cui24 &value) const { return ui24(Get() * value.Get()); };
   inline cui24 operator/(cui24 &value) const { return ui24(Get() / value.Get()); };
   inline cui24 operator%(cui24 &value) const { return ui24(Get() % value.Get()); };
   inline cui24 operator&(cui24 &value) const { return ui24(Get() & value.Get()); };
   inline cui24 operator|(cui24 &value) const { return ui24(Get() | value.Get()); };
   inline cui24 operator^(cui24 &value) const { return ui24(Get() ^ value.Get()); };
   inline cui24 operator<<(cui24 &value) const { return ui24(value.Get() < 24u ? Get() << value.Get() : 0u); };
   inline cui24 operator>>(cui24 &value) const { return ui24(value.Get() < 24u ? Get() >> value.Get() : 0u); };
   inline cui24 operator+=(cui24 &value) { return *this = *this + value; };
   inline cui24 operator-=(cui24 &value) { return *this = *this - value; };
   inline cui24 operator*=(cui24 &value) { return *this = *this * value; };
   inline cui24 operator/=(cui24 &value) { return *this = *this / value; };
   inline cui24 operator%=(cui24 &value) { return *this = *this % value; };
   inline cui24 operator&=(cui24 &value) { return *this = *this & value; };
   inline cui24 operator|=(cui24 &value) { return *this = *this | value; };
   inline cui24 operator^=(cui24 &value) { return *this = *this ^ value; };
   inline cui24 operator<<=(cui24 &value) { return *this = *this << value; };
   inline cui24 operator>>=(cui24 &value) { return *this = *this >> value; };

   // Mixed with an int: the int keeps its full signed value (as if the ui24 were promoted to int) and results wrap to 24 bits.
   // Shift counts >= 24, and negative counts (treated as huge), give 0
   inline cbool operator==(csi32 &value) const { return si32(Get()) == value; }
   inline cbool operator!=(csi32 &value) const { return si32(Get()) != value; }
   inline cbool operator<(csi32 &value) const { return si32(Get()) < value; }
   inline cbool operator>(csi32 &value) const { return si32(Get()) > value; }
   inline cbool operator<=(csi32 &value) const { return si32(Get()) <= value; }
   inline cbool operator>=(csi32 &value) const { return si32(Get()) >= value; }
   inline cbool operator||(csi32 &value) const { return Get() || value; }
   inline cbool operator&&(csi32 &value) const { return Get() && value; }
   inline cui24 operator+(csi32 &value) const { return ui24(Get() + ui32(value)); };
   inline cui24 operator-(csi32 &value) const { return ui24(Get() - ui32(value)); };
   inline cui24 operator*(csi32 &value) const { return ui24(Get() * ui32(value)); };
   inline cui24 operator/(csi32 &value) const { return ui24(si32(Get()) / value); };
   inline cui24 operator%(csi32 &value) const { return ui24(si32(Get()) % value); };
   inline cui24 operator&(csi32 &value) const { return ui24(Get() & ui32(value)); };
   inline cui24 operator|(csi32 &value) const { return ui24(Get() | ui32(value)); };
   inline cui24 operator^(csi32 &value) const { return ui24(Get() ^ ui32(value)); };
   inline cui24 operator<<(csi32 &value) const { return ui24(ui32(value) < 24u ? Get() << value : 0u); };
   inline cui24 operator>>(csi32 &value) const { return ui24(ui32(value) < 24u ? Get() >> value : 0u); };
   inline cui24 operator+=(csi32 &value) { return *this = *this + value; };
   inline cui24 operator-=(csi32 &value) { return *this = *this - value; };
   inline cui24 operator*=(csi32 &value) { return *this = *this * value; };
   inline cui24 operator/=(csi32 &value) { return *this = *this / value; };
   inline cui24 operator%=(csi32 &value) { return *this = *this % value; };
   inline cui24 operator&=(csi32 &value) { return *this = *this & value; };
   inline cui24 operator|=(csi32 &value) { return *this = *this | value; };
   inline cui24 operator^=(csi32 &value) { return *this = *this ^ value; };
   inline cui24 operator<<=(csi32 &value) { return *this = *this << value; };
   inline cui24 operator>>=(csi32 &value) { return *this = *this >> value; };
};

// 24-bit signed integer
struct si24 {
#ifndef _COMMON_TYPES_
   typedef const bool cbool;
   typedef void *ptr;
   typedef __int8  si8;  typedef const si8 csi8;
   typedef __int16 si16; typedef const si16 csi16;
   typedef __int32 si32; typedef const si32 csi32;
   typedef __int64 si64; typedef const si64 csi64;
   typedef   float fl32; typedef const fl32 cfl32;
   typedef  double fl64; typedef const fl64 cfl64;
   typedef unsigned __int8  ui8;  typedef const ui8 cui8;
   typedef unsigned __int16 ui16; typedef const ui16 cui16;
   typedef unsigned __int32 ui32; typedef const ui32 cui32;
   typedef unsigned __int64 ui64; typedef const ui64 cui64;
#endif
   typedef const si24 csi24; typedef si8 (&si8_3)[3]; typedef const si8 (&csi8_3)[3];

   si8 data[3];

   si24(void) = default;
   si24(cui8 value) { data[0] = value; (si16 &)data[1] = 0; }
   si24(csi8 value) { data[0] = value; (si16 &)data[1] = (value & 0x080) ? 0x0FFFF : 0; }
   si24(cui16 value) { (si16 &)data = (si16 &)value; data[2] = 0; }
   si24(csi16 value) { (si16 &)data = (si16 &)value; data[2] = (value & 0x08000) ? 0x0FF : 0; }
   si24(csi8_3 value) { (si16 &)data = (si16 &)value; data[2] = value[2]; }
   si24(cui32 value) { (si16 &)data = (si16 &)value; data[2] = ((si8_3)value)[2]; }
   si24(csi32 value) { (si16 &)data = (si16 &)value; data[2] = ((si8_3)value)[2]; }
   si24(cfl32 value) { csi32 temp = (si32)value; (si16 &)data = (si16 &)temp; data[2] = ((si8_3)temp)[2]; }
   si24(cfl64 value) { csi32 temp = (si32)value; (si16 &)data = (csi16 &)temp; data[2] = ((si8_3)temp)[2]; }

   // Value of the 3 bytes, sign-extended from bit 23 (never reads outside the object)
   inline csi32 Get(void) const { return si32((ui32((cui16 &)data) << 8) | (ui32(ui8(data[2])) << 24)) >> 8; }

   operator cbool(void) const { return Get() != 0; }
   operator cui8(void) const { return (ui8 &)data; }
   operator csi8(void) const { return (si8 &)data; }
   operator cui16(void) const { return (ui16 &)data; }
   operator csi16(void) const { return (si16 &)data; }
   operator csi8_3(void) const { return data; }
   operator cui32(void) const { return ui32(Get()); }
   operator csi32(void) const { return Get(); }
   operator cui64(void) const { return ui64(si64(Get())); }
   operator csi64(void) const { return si64(Get()); }
   operator cfl32(void) const { return fl32(Get()); }
   operator cfl64(void) const { return fl64(Get()); }

   inline csi24 &operator()(void) const { return *this; }
   inline csi24 operator~(void) const { return si24(~Get()); }
   inline csi24 operator-(void) const { return si24(0u - ui32(Get())); }

   inline csi24 operator++(void) { ((ui16 &)data)++; data[2] += ((ui16 &)data == 0); return *this; }
   inline csi24 operator++(int) { csi24 temp = data; ((ui16 &)data)++; data[2] += ((ui16 &)data == 0); return temp; }
   inline csi24 operator--(void) { ((ui16 &)data)--; data[2] -= ((ui16 &)data == 0x0FFFF); return *this; }
   inline csi24 operator--(int) { csi24 temp = data; ((ui16 &)data)--; data[2] -= ((ui16 &)data == 0x0FFFF); return temp; }

   // Signed two's-complement arithmetic; results wrap to 24 bits. Shift counts >= 24, and negative counts (treated as huge),
   // give 0 for << and the sign (0 or -1) for >>
   inline cbool operator==(csi24 &value) const { return Get() == value.Get(); }
   inline cbool operator!=(csi24 &value) const { return Get() != value.Get(); }
   inline cbool operator<(csi24 &value) const { return Get() < value.Get(); }
   inline cbool operator>(csi24 &value) const { return Get() > value.Get(); }
   inline cbool operator<=(csi24 &value) const { return Get() <= value.Get(); }
   inline cbool operator>=(csi24 &value) const { return Get() >= value.Get(); }
   inline cbool operator||(csi24 &value) const { return Get() || value.Get(); }
   inline cbool operator&&(csi24 &value) const { return Get() && value.Get(); }
   inline csi24 operator+(csi24 &value) const { return si24(Get() + value.Get()); };
   inline csi24 operator-(csi24 &value) const { return si24(Get() - value.Get()); };
   inline csi24 operator*(csi24 &value) const { return si24(ui32(Get()) * ui32(value.Get())); };
   inline csi24 operator/(csi24 &value) const { return si24(Get() / value.Get()); };
   inline csi24 operator%(csi24 &value) const { return si24(Get() % value.Get()); };
   inline csi24 operator&(csi24 &value) const { return si24(Get() & value.Get()); };
   inline csi24 operator|(csi24 &value) const { return si24(Get() | value.Get()); };
   inline csi24 operator^(csi24 &value) const { return si24(Get() ^ value.Get()); };
   inline csi24 operator<<(csi24 &value) const { return si24(ui32(value.Get()) < 24u ? ui32(Get()) << value.Get() : 0u); };
   inline csi24 operator>>(csi24 &value) const { return si24(Get() >> (ui32(value.Get()) < 24u ? value.Get() : 23)); };
   inline csi24 operator+=(csi24 &value) { return *this = *this + value; };
   inline csi24 operator-=(csi24 &value) { return *this = *this - value; };
   inline csi24 operator*=(csi24 &value) { return *this = *this * value; };
   inline csi24 operator/=(csi24 &value) { return *this = *this / value; };
   inline csi24 operator%=(csi24 &value) { return *this = *this % value; };
   inline csi24 operator&=(csi24 &value) { return *this = *this & value; };
   inline csi24 operator|=(csi24 &value) { return *this = *this | value; };
   inline csi24 operator^=(csi24 &value) { return *this = *this ^ value; };
   inline csi24 operator<<=(csi24 &value) { return *this = *this << value; };
   inline csi24 operator>>=(csi24 &value) { return *this = *this >> value; };

   // Mixed with an int: the int keeps its full value; same wrapping and shift rules as above
   inline cbool operator==(csi32 &value) const { return Get() == value; }
   inline cbool operator!=(csi32 &value) const { return Get() != value; }
   inline cbool operator<(csi32 &value) const { return Get() < value; }
   inline cbool operator>(csi32 &value) const { return Get() > value; }
   inline cbool operator<=(csi32 &value) const { return Get() <= value; }
   inline cbool operator>=(csi32 &value) const { return Get() >= value; }
   inline cbool operator||(csi32 &value) const { return Get() || value; }
   inline cbool operator&&(csi32 &value) const { return Get() && value; }
   inline csi24 operator+(csi32 &value) const { return si24(ui32(Get()) + ui32(value)); };
   inline csi24 operator-(csi32 &value) const { return si24(ui32(Get()) - ui32(value)); };
   inline csi24 operator*(csi32 &value) const { return si24(ui32(Get()) * ui32(value)); };
   inline csi24 operator/(csi32 &value) const { return si24(Get() / value); };
   inline csi24 operator%(csi32 &value) const { return si24(Get() % value); };
   inline csi24 operator&(csi32 &value) const { return si24(Get() & value); };
   inline csi24 operator|(csi32 &value) const { return si24(Get() | value); };
   inline csi24 operator^(csi32 &value) const { return si24(Get() ^ value); };
   inline csi24 operator<<(csi32 &value) const { return si24(ui32(value) < 24u ? ui32(Get()) << value : 0u); };
   inline csi24 operator>>(csi32 &value) const { return si24(Get() >> (ui32(value) < 24u ? value : 23)); };
   inline csi24 operator+=(csi32 &value) { return *this = *this + value; };
   inline csi24 operator-=(csi32 &value) { return *this = *this - value; };
   inline csi24 operator*=(csi32 &value) { return *this = *this * value; };
   inline csi24 operator/=(csi32 &value) { return *this = *this / value; };
   inline csi24 operator%=(csi32 &value) { return *this = *this % value; };
   inline csi24 operator&=(csi32 &value) { return *this = *this & value; };
   inline csi24 operator|=(csi32 &value) { return *this = *this | value; };
   inline csi24 operator^=(csi32 &value) { return *this = *this ^ value; };
   inline csi24 operator<<=(csi32 &value) { return *this = *this << value; };
   inline csi24 operator>>=(csi32 &value) { return *this = *this >> value; };
};

typedef const    ui24            cui24;
typedef const    si24            csi24;
typedef volatile ui24            vui24;
typedef volatile si24            vsi24;
typedef          ui24 *          ui24ptr;
typedef          si24 *          si24ptr;
typedef const    ui24 *          cui24ptr;
typedef const    si24 *          csi24ptr;
typedef volatile ui24 *          vui24ptr;
typedef volatile si24 *          vsi24ptr;
typedef          ui24 * const    ui24ptrc;
typedef          si24 * const    si24ptrc;
typedef const    ui24 * const    cui24ptrc;
typedef const    si24 * const    csi24ptrc;
typedef volatile ui24 * const    vui24ptrc;
typedef volatile si24 * const    vsi24ptrc;
typedef          ui24 * volatile ui24ptrv;
typedef          si24 * volatile si24ptrv;
typedef const    ui24 * volatile cui24ptrv;
typedef const    si24 * volatile csi24ptrv;
typedef volatile ui24 * volatile vui24ptrv;
typedef volatile si24 * volatile vsi24ptrv;
