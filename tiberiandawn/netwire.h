#ifndef TD_NETWIRE_H
#define TD_NETWIRE_H

/*
** Tiberian Dawn network packets in the PC wire format (see common/netwire.h).
** Lengths are PC wire lengths, not sizeof() of the in-memory structs.
*/

#include "event.h"

enum
{
    NETWIRE_EVENT_HEADER = 6,  // Type, Frame/ID/IsExecuted bitfields, MPlayerID
    NETWIRE_EVENT_DATA = 16,   // the Data union
    NETWIRE_EVENT_FULL = 22,   // a whole EventClass
    NETWIRE_EVENT_TYPE = 1,    // EventClass::EventType
    NETWIRE_FRAMEINFO = 7,     // Data.FrameInfo
    NETWIRE_TARGET = 4,        // TARGET, as in Data.MegaMission.Whom
    NETWIRE_GLOBAL_PACKET = 48 // GlobalPacketType
};

/*
** Event header + Data. The payload is the part of Data a compressed packet
** stores for the event's type: its first Net_Event_Payload_Length(type)
** bytes (RESPONSE_TIME: just Data.FrameInfo.Delay).
*/
void Net_Put_Event_Header(void* wire, const EventClass& event);
void Net_Get_Event_Header(const void* wire, EventClass& event);
int Net_Event_Payload_Length(int type);
int Net_Put_Event_Payload(void* wire, const EventClass& event);
void Net_Get_Event_Payload(const void* wire, EventClass& event);
void Net_Put_Event(void* wire, const EventClass& event);
void Net_Get_Event(const void* wire, EventClass& event);
void Net_Put_Target(void* wire, TARGET target);
TARGET Net_Get_Target(const void* wire);

int Net_Put_Global_Packet(void* wire, const GlobalPacketType& packet);
void Net_Get_Global_Packet(const void* wire, int wirelen, GlobalPacketType& packet);

/*
** Self test: VC_NETWIRE_SELFTEST=<file> makes the game write the decoded
** fields of a fixed set of wire packets to <file> and exit, and checks that
** they encode back to the same bytes. Run on two builds and diff the files.
*/
void Net_Wire_Self_Test(void);

#endif
