# Keyboard Quantizer Mini

![sekigon/keyboard_quantizer/mini](https://i.gyazo.com/aca68f4592ff92eea99a55d710bd2ae3.jpg)

*A keyboard converter powered by QMK*

* Keyboard Maintainer: [sekigon-gonnoc](https://github.com/sekigon-gonnoc)
* Hardware Supported: The hardware of [Keyboard Qauntizer](https://github.com/sekigon-gonnoc/keyboard-quantizer-doc)
* Hardware Availability: Available at [BOOTH](https://nogikes.booth.pm/items/2256612)

Make examples for this keyboard (after setting up your build environment):

    make sekigon/keyboard_quantizer/mini:default
    make sekigon/keyboard_quantizer/mini:vial

The `vial` keymap is the one with Vial support (remapping through the
Vial GUI); the `default` keymap only passes the source keyboard
through unchanged.

Flashing examples for this keyboard:

    make sekigon/keyboard_quantizer/mini:default:flash
    make sekigon/keyboard_quantizer/mini:vial:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 2 ways:

* **Keycode in layout**: Press the key mapped to `QK_BOOT` if it is available
* **Virtser**: Type a command and press Enter through virtser:
  * `boot` (`b`) - jump to bootloader
  * `debug` (`d`) - toggle debug output
  * `version` (`v`) - show firmware version
  * `usbinfo` (`u`) - show USB host port and device status
  * `usbdebug` - dump buffered TinyUSB host debug log (needs a debug build with `CFG_TUSB_DEBUG` > 0)
  * `help` (`h`, `?`) - list commands
