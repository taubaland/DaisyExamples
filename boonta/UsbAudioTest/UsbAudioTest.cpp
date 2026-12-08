// Boonta USB audio bring-up test.
//
// The pedal presents a 2-in/2-out USB audio interface beside USB MIDI.
//   kLoopback = true : the computer's playback is sent straight back as the
//                      record stream (no analog path), and the analog outputs
//                      carry the playback too.
//   kLoopback = false: the analog inputs go to the computer; the computer's
//                      playback is summed into the analog outputs.
// The bypass relays stay as they power up; the left LED shows USB streaming.

#include "daisy_boonta.h"
#include "usbd_uac.h"

using namespace daisy;

static constexpr bool kLoopback = true;

DaisyBoonta    hw;
MidiUsbHandler midi;

static void AudioCallback(AudioHandle::InputBuffer  in,
                          AudioHandle::OutputBuffer out,
                          size_t                    size)
{
    static float ul[256], ur[256];
    if(size > 256)
        size = 256;
    size_t got = UsbAudio_Read(ul, ur, size);
    for(size_t i = got; i < size; i++)
        ul[i] = ur[i] = 0.f;
    if(kLoopback)
        UsbAudio_Write(ul, ur, size);
    else
        UsbAudio_Write(in[0], in[1], size);
    for(size_t i = 0; i < size; i++)
    {
        out[0][i] = (kLoopback ? 0.f : in[0][i]) + ul[i];
        out[1][i] = (kLoopback ? 0.f : in[1][i]) + ur[i];
    }
}

int main(void)
{
    hw.Init();
    hw.SetAudioBlockSize(48);
    MidiUsbHandler::Config cfg;
    cfg.transport_config.periph    = MidiUsbTransport::Config::INTERNAL;
    cfg.transport_config.usb_audio = true;
    midi.Init(cfg);
    midi.StartReceive();
    hw.StartAudio(AudioCallback);
    for(;;)
    {
        midi.Listen();
        while(midi.HasEvents())
            midi.PopEvent();
        System::Delay(1);
    }
}
