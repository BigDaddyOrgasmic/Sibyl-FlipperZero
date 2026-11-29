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
            .tagline = "Something transmitted, but not enough to name it",
            .entry =
                {
                    .what = "A packet was heard on this band, but neither the "
                            "decoder nor the timing fingerprint matched anything "
                            "Sibyl recognises.",
                    .how = "The signal may use a proprietary line code, a "
                           "modulation this preset cannot demodulate, or it may "
                           "simply have been too weak to measure cleanly.",
                    .security = "Nothing can be said about the security of a device "
                                "that has not been identified. An unknown signal is "
                                "not a safe signal and is not a dangerous one.",
                    .limits = "Try moving closer, switching modulation between AM "
                              "and FM, or running Find Band to check the "
                              "transmitter is really on this frequency.",
                },
        },
    [SibClassGateRemote] =
        {
            .name = "Gate remote",
            .tagline = "Garage door, gate or barrier handset",
            .entry =
                {
                    .what = "The handset that opens a garage door, driveway gate or "
                            "car park barrier. Usually a two to four button fob on a "
                            "keyring or clipped to a sun visor.",
                    .how = "A short burst of on-off keyed data, repeated several "
                           "times in a row so that one lost copy does not cost you "
                           "the door. The symbol width is generous - a third of a "
                           "millisecond is typical - because the receiver is cheap.",
                    .security = "Older installations send the same code every time, "
                                "so a recording of one press opens the door forever. "
                                "Newer ones roll the code on each press, which "
                                "defeats a plain replay.",
                    .limits = "Sibyl cannot tell a gate from a garage door: they are "
                              "the same radio link driving different motors. Whether "
                              "this particular remote rolls its code is answered by "
                              "pressing it twice - see the Repeat check.",
                },
        },
    [SibClassCarFob] =
        {
            .name = "Car key fob",
            .tagline = "Vehicle remote locking or car alarm handset",
            .entry =
                {
                    .what = "The lock, unlock and boot-release remote for a car, or "
                            "the handset of an aftermarket car alarm. Not the same "
                            "thing as the immobiliser, which is a separate short "
                            "range link inside the ignition.",
                    .how = "A longer packet than a gate remote, carrying a serial "
                           "number, a button code and a counter that advances on "
                           "every press. Many manufacturers use frequency shift "
                           "keying rather than on-off keying for better range.",
                    .security = "Every car fob sold this century rolls its code, so "
                                "replaying a recording does nothing. The practical "
                                "attack is a relay: two radios that stretch the link "
                                "between key and car across a driveway.",
                    .limits = "Sibyl only hears the fob. It cannot tell you which car "
                              "answered, and it does not decode or store the code. "
                              "For relay attacks specifically, use Cardea.",
                },
        },
    [SibClassTpms] =
        {
            .name = "Tyre sensor",
            .tagline = "TPMS pressure sensor inside a wheel",
            .entry =
                {
                    .what = "A battery powered sensor bolted to the inside of a wheel "
                            "rim, next to the valve. It reports tyre pressure and "
                            "temperature to the car so the dashboard warning light "
                            "knows when to come on.",
                    .how = "A very short, fast packet - a handful of milliseconds at "
                           "tens of microseconds per symbol, usually Manchester coded "
                           "and frequency shift keyed. It transmits every minute or "
                           "so while moving and goes almost silent when parked.",
                    .security = "The packet is not encrypted and contains a fixed "
                                "sensor ID. That ID is effectively a licence plate "
                                "you cannot cover: anyone with a receiver by the road "
                                "can log when your car passes.",
                    .limits = "Sibyl identifies the class of signal, not the vehicle. "
                              "For the tracking angle in detail, including which "
                              "sensor families leak what, see Odograph.",
                },
        },
    [SibClassWeather] =
        {
            .name = "Weather sensor",
            .tagline = "Outdoor temperature, rain or wind transmitter",
            .entry =
                {
                    .what = "The outdoor half of a weather station: a temperature and "
                            "humidity probe, a rain gauge or an anemometer, sending "
                            "readings to the display unit indoors.",
                    .how = "A slow on-off keyed packet of a few dozen bits carrying a "
                           "sensor ID, a channel number and the reading, sent on a "
                           "fixed schedule of roughly every thirty to sixty seconds "
                           "whether anything changed or not.",
                    .security = "Unencrypted and unauthenticated by design. Anyone "
                                "nearby can read the values, and anyone can transmit "
                                "fake ones the display will believe. The stakes are "
                                "usually low, but a frost alarm is worth thinking "
                                "about.",
                    .limits = "The regular schedule is the giveaway. If you caught "
                              "this signal once, wait a minute on the same frequency "
                              "and it should come back on its own.",
                },
        },
    [SibClassDoorbell] =
        {
            .name = "Doorbell",
            .tagline = "Wireless doorbell push button",
            .entry =
                {
                    .what = "The push button beside a front door, talking to a chime "
                            "unit plugged in somewhere inside the house.",
                    .how = "A short fixed code hammered out many times in a row - far "
                           "more repeats than a gate remote uses - because the button "
                           "gets one chance to be heard and its battery only has to "
                           "last for a fraction of a second.",
                    .security = "Almost always a fixed code with no authentication, "
                                "so it can be recorded and replayed. The consequence "
                                "is a chime ringing, which is a nuisance rather than "
                                "a break-in, but the same chip often runs the door "
                                "sensors too.",
                    .limits = "A doorbell and a mains socket remote can use the same "
                              "encoder chip and the same code length. The high repeat "
                              "count is what separates them, and it is a tendency "
                              "rather than a rule.",
                },
        },
    [SibClassSocket] =
        {
            .name = "Remote socket",
            .tagline = "Plug-in mains socket or RF light switch",
            .entry =
                {
                    .what = "A mains socket adapter or in-wall switch controlled from "
                            "a little RF handset - the cheap way to make a lamp or a "
                            "Christmas tree switchable from the sofa.",
                    .how = "A twenty-four bit fixed code from an encoder chip: twenty "
                           "bits of address, four of channel and command. The address "
                           "is set at the factory or, on older units, by DIP switches "
                           "inside the case.",
                    .security = "Trivially replayable, and where the address is set "
                                "by DIP switches the entire keyspace is a few "
                                "thousand combinations. Fine for a lamp, not fine for "
                                "anything that matters.",
                    .limits = "This is the most crowded corner of the 433 MHz band. "
                              "Sockets, doorbells, garden lights and alarm sensors "
                              "all ship the same encoder, so treat the ranking below "
                              "as a shortlist rather than an answer.",
                },
        },
    [SibClassSensor] =
        {
            .name = "Alarm sensor",
            .tagline = "PIR, door contact or smoke detector",
            .entry =
                {
                    .what = "A battery powered sensor reporting to an alarm panel: a "
                            "motion detector, a magnetic door or window contact, or a "
                            "smoke or water detector.",
                    .how = "Silent until something happens, then a short packet "
                            "carrying the sensor ID and an event code, sent once or a "
                            "few times. Most also send a slow supervision heartbeat "
                            "so the panel knows they are still alive.",
                    .security = "Fixed-code sensors can be replayed, but the more "
                                "serious problem is the opposite direction: the link "
                                "is one-way and unauthenticated, so a panel that "
                                "loses contact with a sensor may simply not notice.",
                    .limits = "Sibyl cannot tell a PIR from a door contact from the "
                              "radio alone - they use the same transmitter and differ "
                              "only in the event byte, which is inside the payload.",
                },
        },
    [SibClassBlinds] =
        {
            .name = "Blind motor",
            .tagline = "Roller blind, shutter or awning remote",
            .entry =
                {
                    .what = "The handset for a motorised roller blind, roller shutter, "
                            "awning or projection screen. Often a slim wall-mounted "
                            "remote with up, stop and down.",
                    .how = "A distinctly slow symbol rate compared to a gate remote, "
                           "with a long wake-up preamble to bring the motor's "
                           "receiver out of sleep before the payload starts. Several "
                           "families also use a frequency slightly off the usual "
                           "433.92 centre.",
                    .security = "The mainstream systems roll their codes, so a replay "
                                "does not work. The exposure is physical: a shutter "
                                "that can be opened from the pavement is a window "
                                "that can be opened from the pavement.",
                    .limits = "If your remote is on 433.42 rather than 433.92, Sibyl "
                              "will hear it best on the matching band - run Find Band "
                              "if the capture looks weak or ragged.",
                },
        },
    [SibClassMeter] =
        {
            .name = "Meter / telemetry",
            .tagline = "Utility meter or industrial telemetry",
            .entry =
                {
                    .what = "A gas, water, heat or electricity meter reporting its "
                            "reading for drive-by or fixed-network collection, or a "
                            "similar industrial telemetry node.",
                    .how = "A long, fast frequency shift keyed frame in the 868 or "
                           "915 MHz band, sent on a schedule measured in minutes. "
                           "The frames are much larger than anything a handheld "
                           "remote sends.",
                    .security = "Modern deployments encrypt the payload, older ones "
                                "do not. Even encrypted, the frames are addressed, so "
                                "presence and transmission timing leak occupancy "
                                "patterns for a building.",
                    .limits = "Sibyl measures the shape of the frame only. It does "
                              "not decode meter payloads and cannot tell you which "
                              "utility, meter or premises a frame belongs to.",
                },
        },
    [SibClassIndustrial] =
        {
            .name = "Industrial remote",
            .tagline = "Crane, hoist or site machinery control",
            .entry =
                {
                    .what = "The pendant or belly-box that drives an overhead crane, "
                            "a hoist, a concrete pump or a tail lift - the chunky "
                            "yellow controller with a mushroom stop button.",
                    .how = "Unlike a door remote, which fires once per press, these "
                           "transmit continuously for as long as a control is held, "
                           "so the machine stops the moment the link drops. That "
                           "produces a long unbroken run of repeats.",
                    .security = "Safety-rated systems pair to one machine and use "
                                "rolling codes with a watchdog. Cheap imports do not, "
                                "and a fixed-code hoist controller is a genuinely "
                                "dangerous thing to have on site.",
                    .limits = "The continuous repeat pattern is the signature here. A "
                              "single short capture of one of these looks much like a "
                              "gate remote, so hold the control down while capturing.",
                },
        },
};

