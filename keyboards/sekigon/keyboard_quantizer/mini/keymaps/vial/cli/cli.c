// Copyright 2023 sekigon-gonnoc
// SPDX-License-Identifier: GPL-2.0-or-later

#define EMBEDDED_CLI_IMPL
#include "embedded_cli.h"

#include "debug.h"
#include "bootloader.h"
#include "tusb.h"
#include "pio_usb_ll.h"

extern void tusb_print_debug_buffer(void);

#define CLI_BUFFER_SIZE 1024
static CLI_UINT           cliBuffer[BYTES_TO_CLI_UINTS(CLI_BUFFER_SIZE)];
static EmbeddedCli       *cli             = NULL;
static bool               cli_initialized = false;
static EmbeddedCliConfig *config;
static volatile bool      isLoadMode = false;

void virtser_recv(uint8_t c) {
    if (cli == NULL) return;
    embeddedCliReceiveChar(cli, c);
}

static void writeChar(EmbeddedCli *_, char c) { printf("%c", c); }

static void onVersion(EmbeddedCli *cli, char *args, void *context) {
    printf("firmware version: %s\n", STR(GIT_DESCRIBE));
}

static void onDfu(EmbeddedCli *cli, char *args, void *context) {
    bootloader_jump();
}

static void onDebug(EmbeddedCli *cli, char *args, void *context) {
    debug_enable = !debug_enable;
    printf("debug: %s\n", debug_enable ? "on" : "off");
}

static void onUsbInfo(EmbeddedCli *cli, char *args, void *context) {
    for (int i = 0; i < PIO_USB_ROOT_PORT_CNT; i++) {
        root_port_t *root = PIO_USB_ROOT_PORT(i);
        uint8_t dp_raw = gpio_get(root->pin_dp);
        uint8_t dm_raw = gpio_get(root->pin_dm);
        port_pin_status_t ls = pio_usb_bus_get_line_state(root);
        printf("port%d: init=%d conn=%d susp=%d fs=%d ints=0x%lx dp=%d dm=%d ls=%d\n",
               i, root->initialized, root->connected, root->suspended,
               root->is_fullspeed, (unsigned long)root->ints,
               dp_raw, dm_raw, ls);
    }
    for (uint8_t addr = 1; addr <= CFG_TUH_DEVICE_MAX; addr++) {
        if (tuh_connected(addr)) {
            uint16_t vid = 0, pid = 0;
            tuh_vid_pid_get(addr, &vid, &pid);
            printf("dev%d: vid=0x%04x pid=0x%04x hid_if=%d\n",
                   addr, vid, pid, tuh_hid_instance_count(addr));
        }
    }
}

void cli_init(void) {
    config                     = embeddedCliDefaultConfig();
    config->cliBuffer          = cliBuffer;
    config->cliBufferSize      = CLI_BUFFER_SIZE;
    config->enableAutoComplete = false;
    config->historyBufferSize  = 64;
    config->maxBindingCount    = 16;
    cli                        = embeddedCliNew(config);
    cli->writeChar             = writeChar;
    embeddedCliAddBinding(
        cli, (CliCommandBinding){"version", "Show version", false, NULL,
                                 onVersion});
    embeddedCliAddBinding(cli, (CliCommandBinding){"dfu", "jump to bootloader",
                                                   false, NULL, onDfu});
    embeddedCliAddBinding(
        cli, (CliCommandBinding){"debug", "toggle debug option", false, NULL,
                                 onDebug});
    embeddedCliAddBinding(
        cli, (CliCommandBinding){"usbinfo", "show USB host status", false, NULL,
                                 onUsbInfo});
    cli_initialized = true;
}

void cli_exec(void) {
    if (cli_initialized) embeddedCliProcess(cli);
    
    tusb_print_debug_buffer();
}