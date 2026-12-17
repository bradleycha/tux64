/*----------------------------------------------------------------------------*/
/*                          Copyright (C) Tux64 2026                          */
/*                    https://github.com/bradleycha/tux64                     */
/*----------------------------------------------------------------------------*/
/* n64io/src/tux64-n64io/controller.c - Implementations for controller        */
/*    management.                                                             */
/*----------------------------------------------------------------------------*/

/* glibc chokes unless we enable _DEFAULT_SOURCE.  we need this so we get the */
/* E_IF* definitions.  naturally, this isn't an issue with musl libc. */
#define _DEFAULT_SOURCE

#include "tux64-n64io/tux64-n64io.h"
#include "tux64-n64io/controller.h"

#include <tux64/bitwise.h>

#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <poll.h>
#include <sys/stat.h>
#include <linux/input.h>

/* these are defined in the driver (drivers/input/joystick/n64joy.c) */
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_A          BTN_0
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_B          BTN_1
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_START      BTN_START
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_L          BTN_2
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_R          BTN_3
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_Z          BTN_Z
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_C_UP       BTN_FORWARD
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_C_DOWN     BTN_BACK
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_C_LEFT     BTN_LEFT
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_C_RIGHT    BTN_RIGHT
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_DPAD_UP    BTN_DPAD_UP
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_DPAD_DOWN  BTN_DPAD_DOWN
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_DPAD_LEFT  BTN_DPAD_LEFT
#define TUX64_N64IO_CONTROLLER_BUTTON_CODE_DPAD_RIGHT BTN_DPAD_RIGHT

static struct Tux64N64IoControllerOpenResult
tux64_n64io_controller_open_errno_to_result(
   int err
) {
   struct Tux64N64IoControllerOpenResult result;

   switch (err) {
      case 0:
      case EBUSY:       /* we're not using O_EXCL  */
      case EDQUOT:      /* we're not using O_CREAT */
      case EEXIST:      /* we're not using O_CREAT */
      case EFAULT:      /* fix your code, stupid */
      case EOPNOTSUPP:  /* we're not using O_TMPFILE */
      case EROFS:       /* we're not requesting write access */
      case EWOULDBLOCK: /* we're not using O_NONBLOCK */
         TUX64_UNREACHABLE; 
      case EACCES:
      case EPERM:
         result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_PERMISSION_DENIED;
         break;
      case EINVAL:   /* only way to trip this with valid code is a path with illegal characters */
      case ENOTDIR:
      case ELOOP:
      case ENAMETOOLONG:
         result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_BAD_PATH;
         break;
      case ENODEV:   /* linux kernel bug??? */
      case ENXIO:    /* documented hack shit */
      case ENOENT:   /* finally something that makes sense */
         result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_DEVICE_NOT_PRESENT;
         break;
      case EISDIR:
         result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_NOT_A_DEVICE;
         break;
      case ENOMEM:
      case ENOSPC:
         result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_OUT_OF_MEMORY;
         break;
      default:
         result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_UNKNOWN_ERROR;
         result.payload.unknown_error.code = errno;
         break;
   }

   return result;
}

static void
tux64_n64io_controller_initialize(
   struct Tux64N64IoController * controller,
   int fd
) {
   controller->fd             = fd;
   controller->buttons_prev   = TUX64_LITERAL_UINT16(0u);
   controller->buttons_curr   = TUX64_LITERAL_UINT16(0u);
   controller->stick_prev.x   = TUX64_LITERAL_SINT8(0);
   controller->stick_prev.y   = TUX64_LITERAL_SINT8(0);
   controller->stick_curr.x   = TUX64_LITERAL_SINT8(0);
   controller->stick_curr.y   = TUX64_LITERAL_SINT8(0);
   return;
}

static struct Tux64N64IoControllerOpenResult
tux64_n64io_controller_verify_path(
   const char * path
) {
   struct Tux64N64IoControllerOpenResult result;
   struct stat info;

   if (stat(path, &info) == -1) {
      return tux64_n64io_controller_open_errno_to_result(errno);
   }

   switch (info.st_mode & S_IFMT) {
      case S_IFCHR:
      case S_IFBLK: /* pretty sure it should be a cdev, but whatevs */
      case S_IFLNK: /* no easy way to recurse - just let open() deal with the mess */
         break;
      default:
         result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_NOT_A_DEVICE;
         return result;
   }

   /* should be good, but open() may still fail. */
   result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_OK;
   return result;
}

struct Tux64N64IoControllerOpenResult
tux64_n64io_controller_open_by_path(
   const char * path
) {
   struct Tux64N64IoControllerOpenResult result;
   struct Tux64N64IoController controller;
   int fd;

   /* verify up front if our path is invalid */
   result = tux64_n64io_controller_verify_path(path);
   if (result.status != TUX64_N64IO_CONTROLLER_OPEN_STATUS_OK) {
      return result;
   }

   fd = open(path, O_RDONLY);
   if (fd == -1) {
      return tux64_n64io_controller_open_errno_to_result(errno);
   }

   tux64_n64io_controller_initialize(&controller,  fd);

   result.status = TUX64_N64IO_CONTROLLER_OPEN_STATUS_OK;
   result.payload.ok = controller;
   return result;
}

void
tux64_n64io_controller_close(
   struct Tux64N64IoController * controller
) {
   (void)close(controller->fd);
   return;
}

static struct Tux64N64IoControllerPollResult
tux64_n64io_controller_poll_errno_to_result(
   int err
) {
   struct Tux64N64IoControllerPollResult result;

   switch (err) {
      case 0:
      case EAGAIN:
      case EBADF:
      case EFAULT:
      case EINTR:
      case EISDIR:
      case EINVAL:
         TUX64_UNREACHABLE;
      case EIO:
         result.status = TUX64_N64IO_CONTROLLER_POLL_STATUS_IO_ERROR;
         break;
      default:
         result.status = TUX64_N64IO_CONTROLLER_POLL_STATUS_UNKNOWN_ERROR;
         result.payload.unknown_error.code = err;
         break;
   }

   return result;
}

static void
tux64_n64io_controller_poll_unwrap_event_button(
   Tux64N64IoControllerButtons * buttons,
   const struct input_event * event
) {
   Tux64N64IoControllerButtons button_flag;
   Tux64Boolean is_down;

   switch (event->code) {
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_A:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_A;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_B:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_B;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_START:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_START;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_L:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_L;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_R:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_R;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_Z:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_Z;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_C_UP:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_C_UP;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_C_DOWN:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_C_DOWN;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_C_LEFT:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_C_LEFT;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_C_RIGHT:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_C_RIGHT;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_DPAD_UP:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_DPAD_UP;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_DPAD_DOWN:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_DPAD_DOWN;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_DPAD_LEFT:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_DPAD_LEFT;
         break;
      case TUX64_N64IO_CONTROLLER_BUTTON_CODE_DPAD_RIGHT:
         button_flag = TUX64_N64IO_CONTROLLER_BUTTON_FLAG_DPAD_RIGHT;
         break;
      default:
         /* unknown key - should be unreachable, but if someone is trying to */
         /* run this on a non-N64 controller (or non-n64joy.c driver) or */
         /* some other weird shit happens, just ignore it.  it's only a */
         /* single jump instruction. */
         return;
   }

   is_down = (event->value != 0) ? TUX64_BOOLEAN_TRUE : TUX64_BOOLEAN_FALSE;

   switch (is_down) {
      case TUX64_BOOLEAN_FALSE:
         *buttons = tux64_bitwise_flags_clear_uint32(*buttons, button_flag);
         break;
      case TUX64_BOOLEAN_TRUE:
         *buttons = tux64_bitwise_flags_set_uint32(*buttons, button_flag);
         break;
      default:
         TUX64_UNREACHABLE;
   }

   return;
}

static void
tux64_n64io_controller_poll_unwrap_event_stick(
   struct Tux64N64IoControllerStick * stick,
   const struct input_event * event
) {
   Tux64N64IoControllerStickAxis * axis;
   int pos;

   switch (event->code) {
      case ABS_X:
         axis = &stick->x;
         break;
      case ABS_Y:
         axis = &stick->y;
         break;
      default:
         /* same comment as above for button unwrapping */
         return;
   }

   pos = event->value;

   /* we do this clamping in the case of, again, weird platforms to prevent UB. */
   if (pos > TUX64_SINT8_MAX) {
      *axis = TUX64_LITERAL_SINT8(TUX64_SINT8_MAX);
      return;
   }
   if (pos < TUX64_SINT8_MIN) {
      *axis = TUX64_LITERAL_SINT8(TUX64_SINT8_MIN);
      return;
   }

   *axis = (Tux64SInt8)pos;
   return;
}

static void
tux64_n64io_controller_poll_unwrap_event(
   Tux64N64IoControllerButtons * buttons,
   struct Tux64N64IoControllerStick * stick,
   const struct input_event * event
) {
   if (event->type == EV_KEY) {
      tux64_n64io_controller_poll_unwrap_event_button(buttons, event);
   }
   if (event->type == EV_ABS) {
      tux64_n64io_controller_poll_unwrap_event_stick(stick, event);
   }
   return;
}

static struct Tux64N64IoControllerPollResult
tux64_n64io_controller_poll_events_single(
   int controller_fd,
   Tux64N64IoControllerButtons * buttons,
   struct Tux64N64IoControllerStick * stick,
   Tux64Boolean * remaining_events
) {
   struct Tux64N64IoControllerPollResult result;
   struct pollfd poll_fd;
   int poll_result;
   struct input_event event;
   ssize_t read_bytes;

   poll_fd.fd     = controller_fd;
   poll_fd.events = POLLIN;
   poll_result    = poll(&poll_fd, 1, 0);

   if (poll_result == -1) {
      return tux64_n64io_controller_poll_errno_to_result(errno);
   }
   if (poll_result == 0 || !(poll_fd.revents & POLLIN)) {
      *remaining_events = TUX64_BOOLEAN_FALSE;
      result.status = TUX64_N64IO_CONTROLLER_POLL_STATUS_OK;
      return result;
   }

   read_bytes = read(controller_fd, &event, sizeof(event));
   if (read_bytes == -1) {
      return tux64_n64io_controller_poll_errno_to_result(errno);
   }
   if (read_bytes != sizeof(event)) {
      result.status = TUX64_N64IO_CONTROLLER_POLL_STATUS_INCOMPLETE_EVENT_READ;
      return result;
   }

   tux64_n64io_controller_poll_unwrap_event(buttons, stick, &event);
   result.status = TUX64_N64IO_CONTROLLER_POLL_STATUS_OK;
   return result;
}

static struct Tux64N64IoControllerPollResult
tux64_n64io_controller_poll_events_all(
   int controller_fd,
   Tux64N64IoControllerButtons * buttons,
   struct Tux64N64IoControllerStick * stick
) {
   struct Tux64N64IoControllerPollResult result;
   Tux64Boolean remaining_events;

   remaining_events = TUX64_BOOLEAN_TRUE;

   while (TUX64_BOOLEAN_TRUE) {
      result = tux64_n64io_controller_poll_events_single(
         controller_fd,
         buttons,
         stick,
         &remaining_events
      );
      if (result.status != TUX64_N64IO_CONTROLLER_POLL_STATUS_OK) {
         return result;
      }
      if (remaining_events == TUX64_BOOLEAN_FALSE) {
         break;
      }
   }

   result.status = TUX64_N64IO_CONTROLLER_POLL_STATUS_OK;
   return result;
}

struct Tux64N64IoControllerPollResult
tux64_n64io_controller_poll(
   struct Tux64N64IoController * controller
) {
   struct Tux64N64IoControllerPollResult result;
   Tux64N64IoControllerButtons buttons;
   struct Tux64N64IoControllerStick stick;

   buttons  = controller->buttons_curr;
   stick    = controller->stick_curr;

   result = tux64_n64io_controller_poll_events_all(
      controller->fd,
      &buttons,
      &stick
   );
   if (result.status != TUX64_N64IO_CONTROLLER_POLL_STATUS_OK) {
      return result;
   }

   controller->buttons_prev = controller->buttons_curr;
   controller->buttons_curr = buttons;

   controller->stick_prev = controller->stick_curr;
   controller->stick_curr = stick;

   result.status = TUX64_N64IO_CONTROLLER_POLL_STATUS_OK;
   return result;
}

Tux64N64IoControllerButtons
tux64_n64io_controller_buttons_up(
   const struct Tux64N64IoController * controller
) {
   return ~controller->buttons_curr;
}

Tux64N64IoControllerButtons
tux64_n64io_controller_buttons_down(
   const struct Tux64N64IoController * controller
) {
   return controller->buttons_curr;
}

Tux64N64IoControllerButtons
tux64_n64io_controller_buttons_pressed(
   const struct Tux64N64IoController * controller
) {
   return controller->buttons_curr & ~controller->buttons_prev;
}

Tux64N64IoControllerButtons
tux64_n64io_controller_buttons_released(
   const struct Tux64N64IoController * controller
) {
   return ~controller->buttons_curr & controller->buttons_prev;
}

struct Tux64N64IoControllerStick
tux64_n64io_controller_stick(
   const struct Tux64N64IoController * controller
) {
   return controller->stick_curr;
}

struct Tux64N64IoControllerStickDelta
tux64_n64io_controller_stick_delta(
   const struct Tux64N64IoController * controller
) {
   Tux64N64IoControllerStickAxisDelta px;
   Tux64N64IoControllerStickAxisDelta py;
   Tux64N64IoControllerStickAxisDelta cx;
   Tux64N64IoControllerStickAxisDelta cy;
   struct Tux64N64IoControllerStickDelta delta;

   px = (Tux64N64IoControllerStickAxisDelta)controller->stick_prev.x;
   py = (Tux64N64IoControllerStickAxisDelta)controller->stick_prev.y;
   cx = (Tux64N64IoControllerStickAxisDelta)controller->stick_curr.x;
   cy = (Tux64N64IoControllerStickAxisDelta)controller->stick_curr.y;

   delta.x = cx - px;
   delta.y = cy - py;
   return delta;
}

