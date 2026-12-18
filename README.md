# Snake Nexus SPI Flash Programmer

**ESP32-based external SPI flash identification and read-only diagnostic prototype**

Developed by Snake Nexus Security (Pty) Ltd · v0.3.0-dev

This embedded engineering project uses the Arduino framework and an ESP32 development board to explore external SPI flash identification, serial-based hardware diagnostics, and controlled read-only testing on owner-authorized lab hardware.

## Implemented in the supplied source

- Serial console with Snake Nexus branding and hardware information.
- JEDEC identification and a basic possible-device detection result.
- A limited 256-byte read test.
- Read-only command interface with communication checks and status display.
- Explicitly denied write and erase operations in the current command dispatcher.

## Scope and limitations

This is an early research prototype, not a complete production chip programmer. Full firmware backup, integrity verification, automatic chip compatibility and programming/erase workflows are not implemented. A successful identification response does not establish electrical or device compatibility.

The source uses a fixed SPI configuration and an ESP32 development-board target. Review the actual component documentation, voltage and bus isolation before connecting hardware. Use only isolated, owner-authorized test hardware and synthetic data.

## Build configuration

The supplied PlatformIO file declares the esp32dev board, Arduino framework and an external stable-labelled platform archive. The dependency is not pinned to a verified immutable version. A complete build and a physical test run remain outstanding.

Check the preserved source files without executing the firmware:

```bash
python3 scripts/check_source.py
```

See [source review](docs/SOURCE-REVIEW.md) for known limitations. This package contains no chip dumps, proprietary firmware, compiled firmware images, credentials or private device data.

## Developer contact

Snake Nexus Security (Pty) Ltd · South Africa

- Website: https://snakenexussecurity.netlify.app/
- Email: snakenexusdev@gmail.com
- GitHub: https://github.com/Snake-Nexus-Security

Development snapshot only. Licensing and redistribution rights require owner confirmation. No license is asserted by this package.
