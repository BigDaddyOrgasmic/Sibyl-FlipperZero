#pragma once

#include "sib_library.h"

typedef struct {
    const char* name;
    const char* tagline;
    SibClassEntry entry;
} SibClassRow;

static const SibClassRow sib_classes[SibClassCount] = {
    [SibClassUnknown] =
        {
            .name = "Unidentified",
            .tagline = "Something transmitted, but could not be named",
            .entry =
                {
                    .what = "A packet was heard but nothing matched it.",
                    .how = "Proprietary code, wrong preset or a weak signal.",
                    .security = "An unknown signal is neither safe nor dangerous.",
                    .limits = "Move closer, try the other modulation or Find band.",
                },
        },
    [SibClassGateRemote] =
        {
            .name = "Gate remote",
            .tagline = "Garage, gate or barrier handset",
            .entry =
                {
                    .what = "The fob that opens a driveway gate or garage.",
                    .how = "Short keyed burst, repeated so one lost copy is harmless.",
                    .security = "Older units replay forever; newer ones roll the code.",
                    .limits = "A gate and a garage door are the same radio link.",
                },
        },
    [SibClassCarFob] =
        {
            .name = "Car key fob",
            .tagline = "Vehicle locking or alarm handset",
            .entry =
                {
                    .what = "The lock and unlock remote for a car or alarm.",
                    .how = "Long packet with serial, button code and a counter.",
                    .security = "Rolls every press; replay alone does nothing.",
                    .limits = "Sibyl hears the fob, not the car that answers.",
                },
        },
    [SibClassTpms] =
        {
            .name = "Tyre sensor",
            .tagline = "TPMS pressure sensor inside a wheel",
            .entry =
                {
                    .what = "A battery sensor strapped inside a tyre.",
                    .how = "Short FSK burst every minute or so, often encrypted.",
                    .security = "Can be spoofed; some cars trust a cloned ID.",
                    .limits = "You need a protocol the firmware decodes.",
                },
        },
    [SibClassWeather] =
        {
            .name = "Weather sensor",
            .tagline = "Outdoor temperature, rain or wind transmitter",
            .entry =
                {
                    .what = "A garden sensor for a home weather station.",
                    .how = "Periodic keyed packet on a narrow fixed channel.",
                    .security = "Mostly plaintext and trivially replayable.",
                    .limits = "Many brands look identical in the pulse train.",
                },
        },
    [SibClassDoorbell] =
        {
            .name = "Doorbell",
            .tagline = "Wireless doorbell push button",
            .entry =
                {
                    .what = "The push button outside a door.",
                    .how = "The same code hammered out a dozen times per press.",
                    .security = "Fixed code; a replay rings the bell.",
                    .limits = "Shares its chip with sockets and gate remotes.",
                },
        },
    [SibClassSocket] =
        {
            .name = "Remote socket",
            .tagline = "Mains socket or RF light switch",
            .entry =
                {
                    .what = "A plug-in socket or wall switch on radio.",
                    .how = "Short keyed frame, often one bit per button.",
                    .security = "Fixed code and usually replayable.",
                    .limits = "Cannot tell a socket from a doorbell by shape.",
                },
        },
    [SibClassSensor] =
        {
            .name = "Alarm sensor",
            .tagline = "PIR, door contact or smoke detector",
            .entry =
                {
                    .what = "A battery sensor for a burglar alarm.",
                    .how = "Brief periodic status packet, sometimes supervised.",
                    .security = "Fixed code on cheap systems; replay can bypass.",
                    .limits = "PIR and door contact differ only by a payload byte.",
                },
        },
    [SibClassBlinds] =
        {
            .name = "Blind motor",
            .tagline = "Roller blind, shutter or awning motor",
            .entry =
                {
                    .what = "The motor that drives a shutter or awning.",
                    .how = "Long wake preamble, then a short command frame.",
                    .security = "Somfy RTS rolls; most cheap motors do not.",
                    .limits = "Sibyl cannot tell a blind from an awning.",
                },
        },
    [SibClassMeter] =
        {
            .name = "Meter / telemetry",
            .tagline = "Utility meter or industrial telemetry",
            .entry =
                {
                    .what = "A utility meter or site telemetry transmitter.",
                    .how = "Long structured frames at fixed intervals.",
                    .security = "Often unencrypted and replayable.",
                    .limits = "Rarely decodable; the fingerprint is weak.",
                },
        },
    [SibClassIndustrial] =
        {
            .name = "Industrial remote",
            .tagline = "Crane, hoist or site machinery control",
            .entry =
                {
                    .what = "A heavy-duty remote for site machinery.",
                    .how = "Long frame with addressing and often a checksum.",
                    .security = "Modern units roll or use a challenge.",
                    .limits = "Shares the band with gate and car remotes.",
                },
        },
};
