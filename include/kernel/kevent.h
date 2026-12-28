#ifndef KINPUT_H
#define KINPUT_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/**
 * @file kevent.h
 * @brief Kernel event framework
 *
 * Processes user input using a consumer-driven architecture.
 * Functions which want to process input register an input consumer
 * for the input type they want to process, and the consumer
 * is called whenever an input of that type is recieved.
 */

// TODO: make output an event

/**
 * The kernel keycode set
 */
enum kevent_key {
    KEY_RESERVED,
    KEY_ESC,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_0,
    KEY_MINUS,
    KEY_EQUAL,
    KEY_BACKSPACE,
    KEY_TAB,
    KEY_Q,
    KEY_W,
    KEY_E,
    KEY_R,
    KEY_T,
    KEY_Y,
    KEY_U,
    KEY_I,
    KEY_O,
    KEY_P,
    KEY_LEFTBRACE,
    KEY_RIGHTBRACE,
    KEY_ENTER,
    KEY_LEFTCTRL,
    KEY_A,
    KEY_S,
    KEY_D,
    KEY_F,
    KEY_G,
    KEY_H,
    KEY_J,
    KEY_K,
    KEY_L,
    KEY_SEMICOLON,
    KEY_APOSTROPHE,
    KEY_GRAVE,
    KEY_LEFTSHIFT,
    KEY_BACKSLASH,
    KEY_Z,
    KEY_X,
    KEY_C,
    KEY_V,
    KEY_B,
    KEY_N,
    KEY_M,
    KEY_COMMA,
    KEY_DOT,
    KEY_SLASH,
    KEY_RIGHTSHIFT,
    KEY_KPASTERISK,
    KEY_LEFTALT,
    KEY_SPACE,
    KEY_CAPSLOCK,
    KEY_F1,
    KEY_F2,
    KEY_F3,
    KEY_F4,
    KEY_F5,
    KEY_F6,
    KEY_F7,
    KEY_F8,
    KEY_F9,
    KEY_F10,
    KEY_NUMLOCK,
    KEY_SCROLLLOCK,
    KEY_KP7,
    KEY_KP8,
    KEY_KP9,
    KEY_KPMINUS,
    KEY_KP4,
    KEY_KP5,
    KEY_KP6,
    KEY_KPPLUS,
    KEY_KP1,
    KEY_KP2,
    KEY_KP3,
    KEY_KP0,
    KEY_KPDOT,
    KEY_ZENKAKUHANKAKU = 85,
    KEY_102ND,
    KEY_F11,
    KEY_F12,
    KEY_R0,
    KEY_KATAKANA,
    KEY_HIRAGANA,
    KEY_HENKAN,
    KEY_KATAKANAHIRAGANA,
    KEY_MUHENKAN,
    KEY_KPJPCOMMA,
    KEY_KPENTER,
    KEY_RIGHTCTRL,
    KEY_KPSLASH,
    KEY_SYSRQ,
    KEY_RIGHTALT,
    KEY_LINEFEED,
    KEY_HOME,
    KEY_UP,
    KEY_PAGEUP,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_END,
    KEY_DOWN,
    KEY_PAGEDOWN,
    KEY_INSERT,
    KEY_DELETE,
    KEY_MACRO,
    KEY_MUTE,
    KEY_VOLUMEDOWN,
    KEY_VOLUMEUP,
    KEY_POWER,
    KEY_KPEQUAL,
    KEY_KPPLUSMINUS,
    KEY_PAUSE,
    KEY_SCALE,
    KEY_KPCOMMA,
    KEY_HANGUEL,
    KEY_HANJA,
    KEY_YEN,
    KEY_LEFTMETA,
    KEY_RIGHTMETA,
    KEY_COMPOSE,
};

/**
 * The types of input available
 */
enum kevent_input_type {
    KEVENT_KEY,
    KEVENT_CHAR,
    KEVENT_REL,
    KEVENT_ABS,
    KEVENT_DEVICE
};

/**
 * The core kevent structure.
 * Represents an input event
 */
struct kevent_input {
    enum kevent_input_type type; ///< The type of event

    union {
        struct {
            enum kevent_key keycode; ///< The keycode received
            bool pressed; ///< True for a keydown event, false for a keyup event
        } key; ///< Data associated with a KEVENT_KEY event

        struct {
            char character; ///< The character received
        } ch; ///< Data associated with a KEVENT_CHAR event

        struct {
            int dx; ///< The relative horizontal movement received
            int dy; ///< The relative vertical movement received
        } rel; ///< Data associated with a KEVENT_REL event

        struct {
            int x; ///< The absolute horizontal movement received
            int y; ///< THe absolute vertical movement received
        } abs; ///< Data associated with a KEVENT_ABS event
    };

};

/**
 * The kevent consumer callback function type
 */
typedef void (*kevent_callback_t)(struct kevent_input*);

/**
 * The kevent consumer structure
*/
struct kevent_consumer {
    kevent_callback_t callback; ///< Callback function for this consumer
    enum kevent_input_type type; ///< Input type the function expects
};

/**
 * Register an input consumer.
 * @param consumer kevent consumer structure representing the input consumer to register
 * @return 1 on failure, 0 on success
 */
int kevent_register(struct kevent_consumer consumer);

/**
 * Thread function to process pending events
 * @param arg Unused
 * @return Nothing, runs forever
 */
void* kevent_proc(void* arg);

/**
 * Send an input event
 * @param evt Event structure to send
 * @return 1 on failure, 0 on success
 */
int kinput(struct kevent_input *evt);

#endif