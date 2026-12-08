# ATS25 -- ESP32 / SI4732-SI4735 Multiband DSP Receiver

Firmware for the **ATS25 radio**, based on an ESP32 and the Silicon Labs
**Si4732 / Si4735** receiver IC, with a colour TFT touchscreen and rotary
encoder. This project is derived from the **V5.2b firmware family by
Antonino Russo (IU4ALH)** and extends the radio with integrated digital-mode
decoders and a Wi-Fi web-control interface.

**ATS25 compatibility:** this firmware is intended for the ATS25 hardware
configuration described in this README and in the source code. It adds
remote operation from a web browser on the same Wi-Fi network. In particular,
the web interface gives direct access to the **SSTV and WeFAX decoders**:
you can start and control reception and watch the received images appear
progressively in the browser, without having to look only at the radio's TFT.
RTTY and CW decoded text are also available from the web interface.

> **Important:** this is a community modification, not an official
> release from IU4ALH. Hardware variants sold as ATS25/ATS25+ are not
> all identical. Check your board, display, wiring and Si47xx variant
> before flashing. Keep a working copy of the original firmware so that
> you can restore it.

## Overview

The sketch combines a conventional multiband DSP radio user interface
with a set of receive-only digital communications tools. The receiver
can be operated locally from the touchscreen and rotary encoder, or
remotely from a browser over Wi-Fi. A key feature is that the browser
does not just provide radio controls: it also displays the images decoded
by the **SSTV and WeFAX** modules as they are received. RTTY and CW
decoded text can also be monitored remotely.

The firmware is intended for the **ESP32 WROOM-32** configuration
described in the source code, with a **2.8-inch 240 × 320 TFT using an
ILI9341 controller and touch input**, and an Si4732/Si4735 receiver
connected over I²C.

The radio is a receiver: this firmware does not provide RF transmission.

## Main features

### 1. Multiband radio receiver

The firmware controls the Si473x receiver and provides:

-   FM broadcast reception, including stereo indication and RDS
    services.
-   Longwave (LW), mediumwave (MW) and shortwave (SW) reception.
-   Amateur-band and other preset band ranges, including the 160 m
    through 10 m bands and CB range.
-   AM, LSB, USB and CW reception modes, depending on the selected band
    and receiver configuration.
-   Frequency tuning from the touchscreen and rotary encoder.
-   Configurable tuning steps, bandwidth and BFO for SSB/CW operation.
-   Volume, audio mute and AGC controls.
-   Signal-strength / signal-quality information and an S-meter.
-   Station search (seek) and band scanning tools.
-   Presets, memory-bank functions and saved per-band operating
    parameters.
-   A retro-style tuning display and configurable screen orientation /
    brightness.
-   Squelch, introduced in the V5.2b lineage.

The firmware stores receiver settings and memory data in ESP32 EEPROM
emulation. RTTY and CW decoder preferences are stored separately using
ESP32 Preferences (NVS).

### 2. FM RDS services

When receiving FM stations, the firmware can display the RDS station
name (PS), radio text / information and RDS time data. The RDS
information is also made available to the browser interface.

RDS is an FM feature and depends on the station transmitting valid RDS
data. The sketch includes filtering intended to prevent transient or
partially updated RDS groups from unnecessarily replacing a stable
message.

### 3. RTTY decoder

The integrated RTTY decoder processes the receiver's audio input and
displays decoded Baudot text on the TFT.

Features include:

-   Selectable baud rates: **45.45, 50 and 75 baud**.
-   Selectable mark/space shifts: **170, 450 and 850 Hz**.
-   Adjustable low-tone frequency and two frequency markers on the
    spectrum.
-   Automatic tone-pair tuning assistance.
-   Reverse and USOS options.
-   Signal / squelch indication and decoder statistics.
-   A scrolling decoded-text window.
-   Touchscreen and rotary-encoder operation.

The browser's RTTY text window receives the same decoded character
stream as the local decoder display; it is not a second RTTY
demodulator.

### 4. CW (Morse) decoder

The CW decoder converts received Morse audio into text and presents the
result on the TFT.

Features include:

-   Adjustable CW pitch, with selectable presets from **400 to 1000
    Hz**.
-   Automatic pitch tuning assistance based on the received audio
    spectrum.
-   Fine pitch adjustment using the touchscreen or rotary encoder.
-   WPM indication.
-   A spectrum display and pitch marker.
-   A scrolling decoded-text window.
-   Clear and back controls.

CW text is mirrored to the web terminal from the decoder's text buffer.
The web interface does not run an independent CW decoder.

### 5. SSTV decoder

The integrated SSTV receiver decodes pictures from the radio audio and
draws the received image on the TFT.

The sketch includes:

-   A dedicated SSTV screen.
-   Image reception and progressive line rendering.
-   Decoder status information.
-   Mode-selection / automatic preferred-mode control.
-   Image reset and stop / back controls.
-   Browser-side image display using a canvas, with image lines streamed
    from the ESP32.

The browser view mirrors the image generated by the firmware decoder. It
does not decode a separate copy of the audio.

### 6. WeFAX decoder

The integrated WeFAX decoder receives weather-fax transmissions and
reconstructs the image on the TFT and in the browser.

Available controls and parameters in this build include:

-   Automatic or manual operation.
-   Selectable line rates: **60, 90, 120 and 240 LPM**.
-   IOC selection (the current interface uses **IOC 576**).
-   Start, stop and clear operations.
-   Phasing adjustment.
-   Image wrap / horizontal alignment adjustment.
-   Automatic allocation and release of the image-decoder memory when
    entering and leaving the WeFAX screen.

The rotary encoder is used for the local SL (IOC phasing / slant)
adjustment. The web interface provides image viewing and the supported
WeFAX controls, but does not expose a remote SL adjustment.

As with the other decoders, the web page receives the image produced by
the same WeFAX decoder instance used by the TFT.

### 7. Wi-Fi and browser-based control

The ESP32 connects to a Wi-Fi access point in station mode. Once
connected, the firmware starts:

-   An HTTP server on port **80**, serving the embedded page from
    `WebPage.h`.
-   A WebSocket server on port **81**, used for commands, status
    updates, decoded text and image data.
-   mDNS advertising the receiver as **`ats25.local`** when the network
    supports mDNS.

Open `http://ats25.local/` from a device on the same local network. If
mDNS is unavailable, use the IP address shown by the receiver / network.

The browser interface provides:

-   Frequency entry and tuning-step controls.
-   Band and reception-mode selection.
-   Volume, mute, bandwidth and AGC controls.
-   Station search.
-   RDS station name, radio text and time display.
-   Separate decoder panels for **RTTY/CW text**, **SSTV images** and
    **WeFAX images**.
-   Decoder start/stop and supported decoder-specific controls.
-   Text clearing and saving the received text as a `.txt` file.

The web interface sends commands to the existing firmware functions. It
does not instantiate independent DSP decoders. This is important for
keeping the TFT and browser output aligned.

Wi-Fi credentials and automatic reconnection are handled by the
firmware's Wi-Fi configuration logic. The Wi-Fi screen and connection
state machine are designed to run asynchronously so that network
scanning and connection attempts do not unnecessarily block the radio
user interface.

### 8. Serial remote-control protocol

The firmware also contains a line-oriented serial remote-control
interface at **115200 baud**. It shares the command/status handling used
by the network control layer and can be useful for diagnostics or
external control software.

The browser itself uses WebSockets rather than the browser's Web Serial
API.

## Hardware

### Supported reference configuration

  -----------------------------------------------------------------------
  Component                           Reference hardware / connection
  ----------------------------------- -----------------------------------
  Main MCU                            ESP32 WROOM-32

  Radio receiver                      Silicon Labs Si4735; the sketch
                                      identifies the receiver family as
                                      Si4732/Si4735

  Display                             2.8-inch, 240 × 320 TFT, ILI9341

  Touch controller                    Resistive touch interface supported
                                      through `TFT_eSPI`

  Radio control bus                   I²C

  User input                          Rotary encoder with push switch

  Audio input for digital decoders    Conditioned receiver audio to ESP32
                                      ADC input

  Audio mute                          ESP32 GPIO 27

  Optional clock / BFO                Si5351, selectable at compile time;
                                      the default in this source is the
                                      Si4735 crystal
  -----------------------------------------------------------------------

### Pin assignment from the sketch

The following assignments are taken from the source-code wiring table
for the ESP32 WROOM-32 / 2.8-inch ILI9341 configuration.

  Signal                         ESP32 GPIO
  ---------------------------- ------------
  I²C SDA (Si473x)                       21
  I²C SCL (Si473x)                       22
  Si473x reset                           12
  TFT chip select (CS)                   15
  TFT data / command (D/C)                2
  TFT SPI MOSI / SDI                     23
  TFT SPI clock (SCK)                    18
  TFT backlight control                  14
  Touch chip select (T_CS)                5
  Touch clock (T_CLK)                    18
  Touch MOSI (T_DIN)                     23
  Touch MISO (T_DO)                      19
  Touch interrupt (T_IRQ)                34
  Rotary encoder A                       17
  Rotary encoder B                       16
  Rotary encoder push switch             33
  Battery measurement input              13
  Audio mute                             27
  Conditioned audio input                32

The original wiring notes also show the beeper / audio-input
conditioning and encoder circuitry. Follow the schematic for the exact
analogue conditioning and resistor values; do not connect an
unconditioned audio signal directly to an ESP32 ADC pin.

**Hardware warning:** many ATS25-like radios use different ESP32
modules, TFT wiring, touch calibration, receiver reset wiring or
analogue audio circuits. The pin table above is not a universal ATS25
pinout. Verify the actual hardware before uploading.

## Software requirements

The sketch uses the Arduino framework for ESP32 and the following
libraries / source files.

### Arduino libraries

-   **ESP32 Arduino core** -- provides the ESP32 board support, Wi-Fi,
    EEPROM emulation, Preferences, WebServer, WebSockets dependencies
    and mDNS support used by the sketch.
-   **PU2CLR SI4735 library** -- controls the Si473x receiver over I²C:
    <https://github.com/pu2clr/SI4735>
-   **TFT_eSPI** by Bodmer -- TFT drawing and touch interface:
    <https://github.com/Bodmer/TFT_eSPI>

The Rotary implementation is included with the project. The decoder
modules and their supporting headers are also project files rather than
separate Arduino Library Manager dependencies.

### Project headers

Keep the complete set of project headers alongside the `.ino` file (or
in the corresponding include folders). The sketch directly includes:

-   `WebPage.h`
-   `Rotary.h`
-   `CwDecoder.h`
-   `SstvConfig.h`
-   `SstvDecoder.h`
-   `RttyAdc.h`
-   `RttyDsp.h`
-   `WefaxAdc.h`
-   `WefaxDsp.h`
-   `patch_full.h`
-   `Preset.h`
-   `key.h`
-   `Tahoma_10x12_ru.h`
-   `Tahoma_15x16_ru.h`
-   `DSEG7_Classic_Mini_Regular_34.h`
-   `TFT_Colors.h`
-   `BtnStyleForward.h`

Some of these headers may include additional project-specific files. Use
the complete source package, not only the `.ino` file.

### TFT_eSPI configuration

The firmware expects the **ILI9341 2.8-inch display configuration**
described in the source comments. Configure the TFT_eSPI library for the
correct ILI9341 driver and the pin assignments above.

The original project refers to a `setup1_ILI9341` configuration.
Depending on the TFT_eSPI package layout, this normally means selecting
the corresponding setup in `User_Setup_Select.h` (or installing the
supplied setup files in the TFT_eSPI library's configuration folder).

Do not assume the default TFT_eSPI setup is correct. An incorrect
driver, SPI pin map or touch configuration can cause a blank display,
incorrect colours or non-working touch input.

## Build and upload with Arduino IDE

1.  **Install Arduino IDE.** Use a version compatible with the ESP32
    Arduino core and the libraries selected for this firmware.

2.  **Install ESP32 board support.** In Arduino IDE, open *Preferences*
    and add Espressif's board-manager URL if it is not already present:

    ``` text
    https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
    ```

    Open *Boards Manager*, search for **esp32 by Espressif Systems**,
    and install the ESP32 platform. The source targets the classic ESP32
    WROOM-32; select **ESP32 Dev Module** as the usual generic board
    profile for that module.

3.  **Install the libraries.** Install the PU2CLR `SI4735` library and
    Bodmer's `TFT_eSPI` library. Use the Rotary and decoder headers
    supplied with this project.

4.  **Configure TFT_eSPI.** Select the ILI9341 setup and verify that the
    display and touch pins match the actual hardware.

5.  **Prepare the sketch folder.** Create a folder whose name matches
    the main `.ino` filename. Copy the `.ino` and all required project
    headers into that folder. In particular, keep the matching
    `WebPage.h` in the same sketch folder because the firmware embeds
    that page at compile time.

6.  **Open the sketch.** Open the main `.ino` file in Arduino IDE.

7.  **Select the board and port.** Choose *Tools → Board → ESP32 Arduino
    → ESP32 Dev Module* (or the exact ESP32 profile appropriate to your
    module), then select the USB serial port connected to the receiver.

8.  **Compile first.** Use *Sketch → Verify/Compile*. Resolve
    missing-header or TFT configuration errors before attempting to
    upload.

9.  **Upload.** Connect the receiver by USB and select *Sketch →
    Upload*. If the board does not enter bootloader mode automatically,
    use the boot procedure appropriate to its ESP32 board.

10. **Restart and check the receiver.** Confirm that the Si473x is
    detected, the TFT and touch input work, and the radio receives
    normally before testing the decoders or Wi-Fi page.

### ESP32 core compatibility

This firmware uses the classic ESP32 Arduino APIs and the hardware
configuration of the ESP32 WROOM-32 generation. Keep a known-working
ESP32 core and library combination for reproducible builds. New major
ESP32 core releases can change peripheral APIs or library compatibility;
upgrade only after checking and adapting the sketch and dependencies.

The code's optional Si5351 clock path is disabled by default:

``` cpp
// #define IhaveSI5351
#define IhaveCrystal
```

The default build therefore uses the Si473x crystal. To use an external
Si5351 as the reference clock / BFO, the hardware must include the
correctly wired Si5351 and the corresponding library and configuration;
enabling the macro alone is not sufficient.

## SSB patch notes

The sketch includes `patch_full.h` and transfers the SSB extension patch
to the receiver when required by the firmware. The patch is loaded into
the Si4735's volatile internal RAM and therefore must be transferred
again after a power cycle or reset.

The source comments explain that the SSB patch is separate from the
PU2CLR library and refer to patch material made available by **Vadim
Afonkin**. Check the patch's original terms and restrictions before
redistributing it or using it commercially. The original source also
warns that patching is performed at the user's own risk and that
compatibility with every Si473x module or ATS25 clone is not guaranteed.

## Project lineage and acknowledgements

This firmware builds on the work of several contributors to the ESP32 /
Si473x radio ecosystem:

-   **Antonino Russo -- IU4ALH:** author of the V5.2a / V5.2b
    modifications used as the basis for this firmware. The IU4ALH
    project adds, among other things, the RDS services and the V5.2b
    squelch feature. Repository: <https://github.com/IU4ALH/IU4ALH>
-   **Gert Baak -- PE0MGB:** author of the earlier V3.5 firmware
    identified in the IU4ALH project history as an important foundation.
-   **Ricardo Lima Caratti -- PU2CLR:** author of the SI4735 Arduino
    library and SSB library support: <https://github.com/pu2clr/SI4735>
-   **Bernard Binns:** author of the V4.0 redesign on which later
    firmware generations build.
-   **Lyle Hancock Sr.:** contribution of the squelch function
    incorporated into the V5.2b lineage.
-   **Jim Yasuda:** contribution of the original sprite-button work
    referenced in the firmware history.
-   **Vadim Afonkin:** source of the SSB patch material referenced in
    the sketch comments.

The current derivative also integrates and maintains the RTTY, CW, SSTV
and WeFAX decoder modules, the Wi-Fi / WebSocket control interface and
the browser-side display. These additions are specific to this modified
build and should not be attributed to the upstream IU4ALH repository
unless they are present in that upstream source.

Thanks to all the developers and radio experimenters whose work made
this project possible.

## Safety, compatibility and support

-   This is experimental hobbyist firmware. Flashing it can make a
    device unusable if the target hardware differs from the reference
    configuration.
-   Back up the original firmware and settings before experimenting.
-   Verify the ESP32 module, Si473x chip, TFT controller, touch wiring
    and analogue audio input before applying power or uploading.
-   The SSB patch has separate provenance and restrictions; review its
    terms before redistribution.
-   The project is receive-only. Respect local radio regulations and
    frequency-use rules.
-   No guarantee is made that the sketch will work on every ATS25 /
    ATS25+ clone or custom ESP32-Si473x board.

## Upstream references

-   IU4ALH -- Antonino Russo: <https://github.com/IU4ALH/IU4ALH>
-   PU2CLR SI4735 library: <https://github.com/pu2clr/SI4735>
-   Bodmer TFT_eSPI: <https://github.com/Bodmer/TFT_eSPI>
-   PE0MGB SI4735 ESP32 touchscreen receiver project:
    <https://github.com/pe0mgb/SI4735-Radio-ESP32-Touchscreen-Arduino>

------------------------------------------------------------------------

*README prepared for this modified firmware build. Confirm the exact
file set, board configuration and library versions used in your
repository before publishing a release.*
