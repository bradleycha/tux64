/*----------------------------------------------------------------------------*/
/*                          Copyright (C) Tux64 2026                          */
/*                    https://github.com/bradleycha/tux64                     */
/*----------------------------------------------------------------------------*/
/* n64io/src/tux64-n64io/controller.h - Interfaces for controller management. */
/*----------------------------------------------------------------------------*/

#ifndef _TUX64_N64IO_CONTROLLER_H
#define _TUX64_N64IO_CONTROLLER_H
/*----------------------------------------------------------------------------*/

#include "tux64-n64io/tux64-n64io.h"

/*----------------------------------------------------------------------------*/
/* Bitflags defining various buttons on the controller.                       */
/*----------------------------------------------------------------------------*/
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_A          (1u <<  0u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_B          (1u <<  1u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_START      (1u <<  2u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_L          (1u <<  3u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_R          (1u <<  4u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_Z          (1u <<  5u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_C_UP       (1u <<  6u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_C_DOWN     (1u <<  7u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_C_LEFT     (1u <<  8u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_C_RIGHT    (1u <<  9u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_DPAD_UP    (1u << 10u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_DPAD_DOWN  (1u << 11u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_DPAD_LEFT  (1u << 12u)
#define TUX64_N64IO_CONTROLLER_BUTTON_FLAG_DPAD_RIGHT (1u << 13u)

typedef Tux64UInt16  Tux64N64IoControllerButtons;
typedef Tux64SInt8   Tux64N64IoControllerStickAxis;
typedef Tux64SInt16  Tux64N64IoControllerStickAxisDelta;

struct Tux64N64IoControllerStick {
   Tux64N64IoControllerStickAxis x;
   Tux64N64IoControllerStickAxis y;
};

struct Tux64N64IoControllerStickDelta {
   Tux64N64IoControllerStickAxis x;
   Tux64N64IoControllerStickAxis y;
};

/*----------------------------------------------------------------------------*/
/* Stores the state of an open controller.                                    */
/*----------------------------------------------------------------------------*/
struct Tux64N64IoController {
   int fd;
   Tux64N64IoControllerButtons buttons_prev;
   Tux64N64IoControllerButtons buttons_curr;
   struct Tux64N64IoControllerStick stick_prev;
   struct Tux64N64IoControllerStick stick_curr;
};

enum Tux64N64IoControllerOpenStatus {
   TUX64_N64IO_CONTROLLER_OPEN_STATUS_OK,
   TUX64_N64IO_CONTROLLER_OPEN_STATUS_OUT_OF_MEMORY,
   TUX64_N64IO_CONTROLLER_OPEN_STATUS_BAD_PATH,
   TUX64_N64IO_CONTROLLER_OPEN_STATUS_DEVICE_NOT_PRESENT,
   TUX64_N64IO_CONTROLLER_OPEN_STATUS_NOT_A_DEVICE,
   TUX64_N64IO_CONTROLLER_OPEN_STATUS_PERMISSION_DENIED,
   TUX64_N64IO_CONTROLLER_OPEN_STATUS_DEVICE_IN_USE,
   TUX64_N64IO_CONTROLLER_OPEN_STATUS_UNKNOWN_ERROR
};

struct Tux64N64IoControllerOpenPayloadUnknownError {
   int code;
};

union Tux64N64IoControllerOpenPayload {
   struct Tux64N64IoController ok;
   struct Tux64N64IoControllerOpenPayloadUnknownError unknown_error;
};

struct Tux64N64IoControllerOpenResult {
   enum Tux64N64IoControllerOpenStatus status;
   union Tux64N64IoControllerOpenPayload payload;
};

enum Tux64N64IoControllerPollStatus {
   TUX64_N64IO_CONTROLLER_POLL_STATUS_OK,
   TUX64_N64IO_CONTROLLER_POLL_STATUS_OUT_OF_MEMORY,
   TUX64_N64IO_CONTROLLER_POLL_STATUS_INCOMPLETE_EVENT_READ,
   TUX64_N64IO_CONTROLLER_POLL_STATUS_IO_ERROR,
   TUX64_N64IO_CONTROLLER_POLL_STATUS_UNKNOWN_ERROR
};

struct Tux64N64IoControllerPollPayloadUnknownError {
   int code;
};

union Tux64N64IoControllerPollPayload {
   struct Tux64N64IoControllerPollPayloadUnknownError unknown_error;
};

struct Tux64N64IoControllerPollResult {
   enum Tux64N64IoControllerPollStatus status;
   union Tux64N64IoControllerPollPayload payload;
};

/*----------------------------------------------------------------------------*/
/* Attempts to open a controller from its device path.  The device path       */
/* usually looks something like /dev/input/event*.  The controller must be    */
/* closed once done using.                                                    */
/*----------------------------------------------------------------------------*/
struct Tux64N64IoControllerOpenResult
tux64_n64io_controller_open_by_path(
   const char * path
);

/*----------------------------------------------------------------------------*/
/* Closes the given controller, freeing up allocated resources and file       */
/* handles.                                                                   */
/*----------------------------------------------------------------------------*/
void
tux64_n64io_controller_close(
   struct Tux64N64IoController * controller
);

/*----------------------------------------------------------------------------*/
/* Attempts to poll the given controller for new inputs, updating its state.  */
/*----------------------------------------------------------------------------*/
struct Tux64N64IoControllerPollResult
tux64_n64io_controller_poll(
   struct Tux64N64IoController * controller
);

/*----------------------------------------------------------------------------*/
/* Gets the state of all buttons after the last poll operation.               */
/*----------------------------------------------------------------------------*/
Tux64N64IoControllerButtons
tux64_n64io_controller_buttons_up(
   const struct Tux64N64IoController * controller
);
Tux64N64IoControllerButtons
tux64_n64io_controller_buttons_down(
   const struct Tux64N64IoController * controller
);
Tux64N64IoControllerButtons
tux64_n64io_controller_buttons_pressed(
   const struct Tux64N64IoController * controller
);
Tux64N64IoControllerButtons
tux64_n64io_controller_buttons_released(
   const struct Tux64N64IoController * controller
);

/*----------------------------------------------------------------------------*/
/* Gets the state of the control stick after the last poll operation.         */
/*----------------------------------------------------------------------------*/
struct Tux64N64IoControllerStick
tux64_n64io_controller_stick(
   const struct Tux64N64IoController * controller
);

/*----------------------------------------------------------------------------*/
/* Gets the deltas of the control stick after the last poll operation.        */
/*----------------------------------------------------------------------------*/
struct Tux64N64IoControllerStickDelta
tux64_n64io_controller_stick_delta(
   const struct Tux64N64IoController * controller
);

/*----------------------------------------------------------------------------*/
#endif /* _TUX64_N64IO_CONTROLLER_H */

