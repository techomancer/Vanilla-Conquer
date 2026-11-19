/*
** Tiberian Dawn network packets in the PC wire format, see common/netwire.h.
** Offsets are those of the PC (x86, packed, 1 byte enums) structs:
**
**   EventClass (22 bytes)          GlobalPacketType (48 bytes)
**    0  Type (1)                    0  Command (1)
**    1  Frame:27 ID:4 IsExecuted:1  1  Name[12]
**    5  MPlayerID (1)              13  union (35)
**    6  Data union (16)
*/

#include "function.h"
#include "netwire.h"
#include "common/netwire.h"

#include <stdlib.h>

/*
** Wire length of the Data each event type stores in a compressed packet
** (EventClass::EventLength as computed by the PC builds).
*/
static const unsigned char WirePayloadLength[EventClass::LAST_EVENT] = {
    0,  // EMPTY
    4,  // ALLY             Data.General
    13, // MEGAMISSION      Data.MegaMission
    4,  // IDLE             Data.Target
    4,  // SCATTER          Data.Target
    0,  // DESTRUCT
    0,  // DEPLOY
    3,  // PLACE            Data.Place
    0,  // OPTIONS
    4,  // GAMESPEED        Data.General
    5,  // PRODUCE          Data.Specific
    1,  // SUSPEND          Data.Specific.Type
    1,  // ABANDON          Data.Specific.Type
    4,  // PRIMARY          Data.Target
    6,  // SPECIAL_PLACE    Data.Special
    0,  // EXIT
    10, // ANIMATION        Data.Anim
    4,  // REPAIR           Data.Target
    4,  // SELL             Data.Target
    16, // SPECIAL          Data.Options
    0,  // FRAMESYNC
    0,  // MESSAGE
    1,  // RESPONSE_TIME    Data.FrameInfo.Delay
    7,  // FRAMEINFO        Data.FrameInfo
    8,  // ARCHIVE          Data.NavCom
    4,  // TIMING           Data.Timing
    2,  // PROCESS_TIME     Data.ProcessTime
};

template <class IO> static void Xfer_Special(IO& io, int o, SpecialClass& s)
{
    int b = o * 8;
    NW_BITS(io, b + 0, 1, s.IsEasy);
    NW_BITS(io, b + 1, 1, s.IsDifficult);
    NW_BITS(io, b + 2, 1, s.IsSpeedBuild);
    NW_BITS(io, b + 3, 1, s.IsSeparate);
    NW_BITS(io, b + 4, 1, s.IsDefenderAdvantage);
    NW_BITS(io, b + 5, 1, s.IsNamed);
    NW_BITS(io, b + 6, 1, s.IsFromInstall);
    NW_BITS(io, b + 7, 1, s.IsCaptureTheFlag);
    NW_BITS(io, b + 8, 1, s.IsVisibleTarget);
    NW_BITS(io, b + 9, 1, s.IsJuvenile);
    NW_BITS(io, b + 10, 1, s.IsSmartDefense);
    NW_BITS(io, b + 11, 1, s.IsTreeTarget);
    NW_BITS(io, b + 12, 1, s.IsMCVDeploy);
    NW_BITS(io, b + 13, 1, s.IsVisceroids);
    NW_BITS(io, b + 14, 1, s.IsMonoEnabled);
    NW_BITS(io, b + 15, 1, s.IsInert);
    NW_BITS(io, b + 16, 1, s.IsShowPath);
    NW_BITS(io, b + 17, 1, s.IsThreePoint);
    NW_BITS(io, b + 18, 1, s.IsTGrowth);
    NW_BITS(io, b + 19, 1, s.IsTSpread);
    NW_BITS(io, b + 20, 1, s.IsTFast);
    NW_BITS(io, b + 21, 1, s.IsRoad);
    NW_BITS(io, b + 22, 1, s.IsScatter);
    NW_BITS(io, b + 23, 1, s.IsJurassic);
    NW_BITS(io, b + 24, 1, s.IsVariation);
    NW_BITS(io, b + 25, 1, s.IsGross);
    NW_BITS(io, b + 26, 1, s.IsScrollMod);
    NW_BITS(io, b + 27, 1, s.IsEarlyWin);
    NW(io, o + 4, 4, true, s.HealthBarDisplayMode);
    NW(io, o + 8, 4, true, s.ResourceBarDisplayMode);
    NW_BITS(io, b + 12 * 8, 1, s.ModernBalance);
}

template <class IO> static void Xfer_Event_Header(IO& io, EventClass& e)
{
    NW(io, 0, 1, false, e.Type);
    NW_BITS(io, 8, 27, e.Frame);
    NW_BITS(io, 35, 4, e.ID);
    NW_BITS(io, 39, 1, e.IsExecuted);
    NW(io, 5, 1, false, e.MPlayerID);
}

/*
** The Data fields of the event's type that lie in the first 'limit' bytes of
** the union, the union starting at wire offset 'o'.
*/
template <class IO> static void Xfer_Event_Data(IO& io, int o, EventClass& e, int limit)
{
#define F(off, size, sgn, field)                                                                                       \
    if ((off) + (size) <= limit) {                                                                                     \
        NW(io, o + (off), size, sgn, field);                                                                           \
    }
    switch (e.Type) {
    case EventClass::ALLY:
    case EventClass::GAMESPEED:
        F(0, 4, true, e.Data.General.Value);
        break;
    case EventClass::MEGAMISSION:
        F(0, 4, true, e.Data.MegaMission.Whom);
        F(4, 1, true, e.Data.MegaMission.Mission);
        F(5, 4, true, e.Data.MegaMission.Target);
        F(9, 4, true, e.Data.MegaMission.Destination);
        break;
    case EventClass::IDLE:
    case EventClass::SCATTER:
    case EventClass::PRIMARY:
    case EventClass::REPAIR:
    case EventClass::SELL:
        F(0, 4, true, e.Data.Target.Whom);
        break;
    case EventClass::PLACE:
        F(0, 1, false, e.Data.Place.Type);
        F(1, 2, true, e.Data.Place.Cell);
        break;
    case EventClass::PRODUCE:
    case EventClass::SUSPEND:
    case EventClass::ABANDON:
        F(0, 1, false, e.Data.Specific.Type);
        F(1, 4, true, e.Data.Specific.ID);
        break;
    case EventClass::SPECIAL_PLACE:
        F(0, 4, true, e.Data.Special.ID);
        F(4, 2, true, e.Data.Special.Cell);
        break;
    case EventClass::ANIMATION:
        F(0, 1, true, e.Data.Anim.What);
        F(1, 1, true, e.Data.Anim.Owner);
        F(2, 4, false, e.Data.Anim.Where);
        F(6, 4, true, e.Data.Anim.Visible);
        break;
    case EventClass::SPECIAL:
        if (limit >= 16) {
            Xfer_Special(io, o, e.Data.Options.Data);
        }
        break;
    case EventClass::RESPONSE_TIME:
    case EventClass::FRAMEINFO:
    case EventClass::FRAMESYNC:
        F(0, 4, false, e.Data.FrameInfo.CRC);
        F(4, 2, false, e.Data.FrameInfo.CommandCount);
        F(6, 1, false, e.Data.FrameInfo.Delay);
        break;
    case EventClass::ARCHIVE:
        F(0, 4, true, e.Data.NavCom.Whom);
        F(4, 4, true, e.Data.NavCom.Where);
        break;
    case EventClass::TIMING:
        F(0, 2, false, e.Data.Timing.DesiredFrameRate);
        F(2, 2, false, e.Data.Timing.MaxAhead);
        break;
    case EventClass::PROCESS_TIME:
        F(0, 2, false, e.Data.ProcessTime.AverageTicks);
        break;
    default:
        break;
    }
#undef F
}

/* Compressed packets store a type's payload; RESPONSE_TIME stores only Delay. */
template <class IO> static void Xfer_Event_Payload(IO& io, int o, EventClass& e)
{
    if (e.Type == EventClass::RESPONSE_TIME) {
        NW(io, o, 1, false, e.Data.FrameInfo.Delay);
    } else {
        Xfer_Event_Data(io, o, e, Net_Event_Payload_Length(e.Type));
    }
}

template <class IO> static void Xfer_Event(IO& io, EventClass& e)
{
    Xfer_Event_Header(io, e);
    Xfer_Event_Data(io, NETWIRE_EVENT_HEADER, e, NETWIRE_EVENT_DATA);
}

int Net_Event_Payload_Length(int type)
{
    if (type < 0 || type >= EventClass::LAST_EVENT) {
        return 0;
    }
    return WirePayloadLength[type];
}

void Net_Put_Event_Header(void* wire, const EventClass& event)
{
    NetWireWriter io(wire);
    Xfer_Event_Header(io, const_cast<EventClass&>(event));
}

void Net_Get_Event_Header(const void* wire, EventClass& event)
{
    NetWireReader io(wire);
    Xfer_Event_Header(io, event);
}

int Net_Put_Event_Payload(void* wire, const EventClass& event)
{
    NetWireWriter io(wire);
    Xfer_Event_Payload(io, 0, const_cast<EventClass&>(event));
    return Net_Event_Payload_Length(event.Type);
}

void Net_Get_Event_Payload(const void* wire, EventClass& event)
{
    NetWireReader io(wire);
    memset(&event.Data, 0, sizeof(event.Data));
    Xfer_Event_Payload(io, 0, event);
}

void Net_Put_Event(void* wire, const EventClass& event)
{
    memset(wire, 0, NETWIRE_EVENT_FULL);
    NetWireWriter io(wire);
    Xfer_Event(io, const_cast<EventClass&>(event));
}

void Net_Get_Event(const void* wire, EventClass& event)
{
    NetWireReader io(wire);
    memset(&event.Data, 0, sizeof(event.Data));
    Xfer_Event(io, event);
}

void Net_Put_Target(void* wire, TARGET target)
{
    NetWireWriter io(wire);
    NW(io, 0, 4, true, target);
}

TARGET Net_Get_Target(const void* wire)
{
    TARGET target;
    NetWireReader io(wire);
    NW(io, 0, 4, true, target);
    return target;
}

/***************************************************************************
** GlobalPacketType: Command, Name, then the union member of the command.
*/
template <class IO> static void Xfer_Global_Packet(IO& io, GlobalPacketType& p)
{
    const int o = 13;
    NW(io, 0, 1, false, p.Command);
    NW_BYTES(io, 1, MPLAYER_NAME_MAX, p.Name);
    switch (p.Command) {
    case NET_ANSWER_GAME:
        NW(io, o + 0, 4, true, p.GameInfo.Version);
        NW_BITS(io, (o + 4) * 8, 1, p.GameInfo.IsOpen);
        break;
    case NET_ANSWER_PLAYER:
    case NET_QUERY_JOIN:
    case NET_CONFIRM_JOIN:
        NW(io, o + 0, 1, true, p.PlayerInfo.House);
        NW(io, o + 1, 4, false, p.PlayerInfo.Color);
        NW(io, o + 5, 4, false, p.PlayerInfo.NameCRC);
        break;
    case NET_GAME_OPTIONS:
        NW(io, o + 0, 1, false, p.ScenarioInfo.Scenario);
        NW(io, o + 1, 4, false, p.ScenarioInfo.Credits);
        NW_BITS(io, (o + 4) * 8 + 8, 1, p.ScenarioInfo.IsBases);
        NW_BITS(io, (o + 4) * 8 + 9, 1, p.ScenarioInfo.IsTiberium);
        NW_BITS(io, (o + 4) * 8 + 10, 1, p.ScenarioInfo.IsGoodies);
        NW_BITS(io, (o + 4) * 8 + 11, 1, p.ScenarioInfo.IsGhosties);
        NW(io, o + 9, 1, false, p.ScenarioInfo.BuildLevel);
        NW(io, o + 10, 1, false, p.ScenarioInfo.UnitCount);
        NW(io, o + 11, 4, true, p.ScenarioInfo.Seed);
        Xfer_Special(io, o + 15, p.ScenarioInfo.Special);
        NW(io, o + 31, 4, false, p.ScenarioInfo.GameSpeed);
        break;
    case NET_MESSAGE:
        NW_BYTES(io, o + 0, COMPAT_MESSAGE_LENGTH, p.Message.Buf);
        NW(io, o + 28, 1, false, p.Message.ID);
        NW(io, o + 29, 4, false, p.Message.NameCRC);
        break;
    case NET_GO:
        NW(io, o + 0, 4, true, p.ResponseTime.OneWay);
        break;
    default: // NET_QUERY_GAME, NET_QUERY_PLAYER, NET_REJECT_JOIN, NET_SIGN_OFF, NET_PING
        break;
    }
}

int Net_Put_Global_Packet(void* wire, const GlobalPacketType& packet)
{
    memset(wire, 0, NETWIRE_GLOBAL_PACKET);
    NetWireWriter io(wire);
    Xfer_Global_Packet(io, const_cast<GlobalPacketType&>(packet));
    return NETWIRE_GLOBAL_PACKET;
}

void Net_Get_Global_Packet(const void* wire, int wirelen, GlobalPacketType& packet)
{
    unsigned char buf[NETWIRE_GLOBAL_PACKET];
    memset(buf, 0, sizeof(buf));
    memcpy(buf, wire, wirelen < (int)sizeof(buf) ? wirelen : (int)sizeof(buf));
    memset(&packet, 0, sizeof(packet));
    NetWireReader io(buf);
    Xfer_Global_Packet(io, packet);
}

/***************************************************************************
** Self test.
*/

/* Marks the wire bytes and bits the visitor covers. */
class NetWireCoverage
{
public:
    enum
    {
        IsReading = 0
    };
    NetWireCoverage(unsigned char* mask)
        : Mask(mask)
    {
    }
    void Field(int off, int size, bool, long&, const char*)
    {
        memset(Mask + off, 0xFF, size);
    }
    void Bits(int bit, int width, unsigned&, const char*)
    {
        for (int i = 0; i < width; i++, bit++) {
            Mask[bit >> 3] |= (unsigned char)(1 << (bit & 7));
        }
    }
    void Bytes(int off, int size, void*, const char*)
    {
        memset(Mask + off, 0xFF, size);
    }

private:
    unsigned char* Mask;
};

static unsigned long SelfTestSeed = 12345;

static void Fill_Random(unsigned char* buf, int len)
{
    for (int i = 0; i < len; i++) {
        SelfTestSeed = SelfTestSeed * 1103515245UL + 12345UL;
        buf[i] = (unsigned char)(SelfTestSeed >> 16);
    }
}

static int Check(FILE* fp, const char* what, const unsigned char* a, const unsigned char* b, const unsigned char* mask, int len)
{
    for (int i = 0; i < len; i++) {
        if ((a[i] ^ b[i]) & mask[i]) {
            fprintf(fp, "  MISMATCH %s at byte %d: %02x != %02x (mask %02x)\n", what, i, a[i], b[i], mask[i]);
            return 1;
        }
    }
    return 0;
}

/* The PC builds keep the wire layout in memory: there the raw struct must match too. */
static bool Native_Is_Wire_Layout(void)
{
    const unsigned one = 1;
    return *(const unsigned char*)&one == 1 && sizeof(EventClass) == NETWIRE_EVENT_FULL
           && sizeof(GlobalPacketType) == NETWIRE_GLOBAL_PACKET;
}

void Net_Wire_Self_Test(void)
{
    const char* path = getenv("VC_NETWIRE_SELFTEST");
    if (path == NULL || !*path) {
        return;
    }
    FILE* fp = fopen(path, "w");
    if (fp == NULL) {
        exit(2);
    }
    int errors = 0;
    bool native = Native_Is_Wire_Layout();
    fprintf(fp, "netwire self test (native layout check %s)\n", native ? "on" : "off");

    for (int type = 0; type < EventClass::LAST_EVENT; type++) {
        for (int round = 0; round < 3; round++) {
            unsigned char wire[64], back[64], mask[64];
            EventClass e;

            /* Full events, as in COMM_PROTOCOL_SINGLE_NO_COMP and the frame headers. */
            Fill_Random(wire, NETWIRE_EVENT_FULL);
            wire[0] = (unsigned char)type;
            memset(&e, 0, sizeof(e));
            Net_Get_Event(wire, e);
            fprintf(fp, "event %s round %d\n", EventClass::EventNames[type], round);
            NetWireDumper dump(fp);
            Xfer_Event(dump, e);
            Net_Put_Event(back, e);
            memset(mask, 0, sizeof(mask));
            NetWireCoverage cover(mask);
            Xfer_Event(cover, e);
            errors += Check(fp, "event", wire, back, mask, NETWIRE_EVENT_FULL);
            if (native) {
                errors += Check(fp, "event native", wire, (unsigned char*)&e, mask, NETWIRE_EVENT_FULL);
            }

            /* Compressed payload. */
            int len = Net_Event_Payload_Length(type);
            Fill_Random(wire, len);
            memset(&e, 0, sizeof(e));
            e.Type = (EventClass::EventType)type;
            Net_Get_Event_Payload(wire, e);
            fprintf(fp, "payload %s round %d len %d\n", EventClass::EventNames[type], round, len);
            Xfer_Event_Payload(dump, 0, e);
            memset(back, 0, sizeof(back));
            if (Net_Put_Event_Payload(back, e) != len) {
                fprintf(fp, "  MISMATCH payload length\n");
                errors++;
            }
            memset(mask, 0, sizeof(mask));
            Xfer_Event_Payload(cover, 0, e);
            for (int i = 0; i < len; i++) {
                if (mask[i] != 0xFF && type != EventClass::SPECIAL) {
                    fprintf(fp, "  payload byte %d not covered (mask %02x)\n", i, mask[i]);
                }
            }
            errors += Check(fp, "payload", wire, back, mask, len);
            if (native) {
                const unsigned char* data = (const unsigned char*)&e.Data;
                if (type == EventClass::RESPONSE_TIME) {
                    data = (const unsigned char*)&e.Data.FrameInfo.Delay;
                }
                errors += Check(fp, "payload native", wire, data, mask, len);
            }
        }
    }

    static const NetCommandType commands[] = {NET_QUERY_GAME,
                                              NET_ANSWER_GAME,
                                              NET_QUERY_PLAYER,
                                              NET_ANSWER_PLAYER,
                                              NET_QUERY_JOIN,
                                              NET_CONFIRM_JOIN,
                                              NET_REJECT_JOIN,
                                              NET_GAME_OPTIONS,
                                              NET_SIGN_OFF,
                                              NET_GO,
                                              NET_MESSAGE,
                                              NET_PING};
    for (unsigned c = 0; c < sizeof(commands) / sizeof(commands[0]); c++) {
        unsigned char wire[NETWIRE_GLOBAL_PACKET], back[NETWIRE_GLOBAL_PACKET], mask[NETWIRE_GLOBAL_PACKET];
        GlobalPacketType p;
        Fill_Random(wire, sizeof(wire));
        wire[0] = (unsigned char)commands[c];
        Net_Get_Global_Packet(wire, sizeof(wire), p);
        fprintf(fp, "global packet %d\n", (int)commands[c]);
        NetWireDumper dump(fp);
        Xfer_Global_Packet(dump, p);
        Net_Put_Global_Packet(back, p);
        memset(mask, 0, sizeof(mask));
        NetWireCoverage cover(mask);
        Xfer_Global_Packet(cover, p);
        errors += Check(fp, "global packet", wire, back, mask, sizeof(wire));
        if (native) {
            errors += Check(fp, "global packet native", wire, (unsigned char*)&p, mask, sizeof(wire));
        }
    }

    fprintf(fp, "errors: %d\n", errors);
    fclose(fp);
    exit(errors ? 1 : 0);
}
