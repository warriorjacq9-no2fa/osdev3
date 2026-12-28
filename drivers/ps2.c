#include <kernel/klog.h>
#include <stdbool.h>
#include <kernel/kevent.h>
#include <drivers/ps2.h>
#include <io.h>
#include <ctype.h>

static char ps2_sc1[] = {
    0, 0,
    '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' ', 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0,
    '7', '8', '9', '-',
    '4', '5', '6', '+',
    '1', '2', '3', '0', '.',
    0, 0, 0, 0
};

static char upper[] = {
    '"', '(', ')', '*', '+', '<', '_', '>', '?',
    ')', '!', '@', '#', '$', '%', '^', '&', '*', '(',
    ':', ':', '<', '+'
};

static bool ext, shift, caps;

void ps2_irq() {
    uint8_t sc = inb(0x60);
    struct kevent_input evt;
    evt.type = KEVENT_KEY;
    if(ext) { // TODO: PS/2 extended
        ext = false;
        switch(sc & ~0x80) {
            case 0x1C: evt.key.keycode = KEY_KPENTER; break;
            case 0x1D: evt.key.keycode = KEY_RIGHTCTRL; break;
            case 0x20: evt.key.keycode = KEY_MUTE; break;
            case 0x2E: evt.key.keycode = KEY_VOLUMEDOWN; break;
            case 0x30: evt.key.keycode = KEY_VOLUMEUP; break;
            case 0x35: evt.key.keycode = KEY_KPSLASH; break;
            case 0x38: evt.key.keycode = KEY_RIGHTALT; break;
            case 0x47: evt.key.keycode = KEY_HOME; break;
            case 0x48: evt.key.keycode = KEY_UP; break;
            case 0x49: evt.key.keycode = KEY_PAGEUP; break;
            case 0x4B: evt.key.keycode = KEY_LEFT; break;
            case 0x4D: evt.key.keycode = KEY_RIGHT; break;
            case 0x4F: evt.key.keycode = KEY_END; break;
            case 0x50: evt.key.keycode = KEY_DOWN; break;
            case 0x51: evt.key.keycode = KEY_PAGEDOWN; break;
            case 0x52: evt.key.keycode = KEY_INSERT; break;
            case 0x53: evt.key.keycode = KEY_DELETE; break;
            case 0x5B: evt.key.keycode = KEY_LEFTMETA; break;
            case 0x5C: evt.key.keycode = KEY_RIGHTMETA; break;
        }
        evt.key.pressed = (sc & 0x80) ? false : true;
        kinput(&evt);
    } else {
        if(sc == 0xE0) {
            ext = true;
            return;
        }
        // No translation needed for non-extended SC1 keys since
        // they line up with the Kernel API keycodes
        evt.key.keycode = sc & ~0x80;
        evt.key.pressed = (sc & 0x80) ? false : true;
        kinput(&evt);
        
        // Send a character event as well
        evt.type = KEVENT_CHAR;
        char c = 0;
        switch(sc) {
            case 0x2A: // LSHIFT
            case 0x36: // RSHIFT
                shift = true;
                break;

            case 0xAA: // LSHIFT
            case 0xB6: // RSHIFT
                shift = false;
                break;
            
            case 0x3A: // CAPSLK
                caps = !caps;
                break;
            
            default:
                if(sc < sizeof(ps2_sc1) && ps2_sc1[sc]) {
                    c = ps2_sc1[sc];
                    if(shift) {
                        switch(c) {
                            case '[': c = '{'; break;
                            case '\\': c = '|'; break;
                            case ']': c = '}'; break;
                            case '`': c = '~'; break;

                            default:
                                if(c - '\'' < sizeof(upper)) c = upper[c - '\''];
                                break;
                        }
                    }
                    if(shift != caps && isalpha(c)) c -= ('a' - 'A');
                }
                break;
        }
        if(c) {
            evt.ch.character = c;
            kinput(&evt);
        }
    }
}