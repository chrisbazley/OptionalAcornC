#include <limits.h>
#include <stdint.h>
#include "colourdbox.h"
#include "dcs.h"
#include "event.h"
#include "fileinfo.h"
#include "flex.h"
#include "fontdbox.h"
#include "gadgets.h"
#include "iconbar.h"
#include "kernel.h"
#include "menu.h"
#include "printdbox.h"
#include "proginfo.h"
#include "quit.h"
#include "saveas.h"
#include "scale.h"
#include "scrolllist.h"
#include "swis.h"
#include "textarea.h"
#include "toolbox.h"
#include "wimp.h"
#include "wimplib.h"
#include "window.h"

/* Compiling this translation unit verifies that the public headers are
 * mutually compatible and diagnostic-free. */

#if defined(USE_OPTIONAL) && defined(__clang__)
#if __has_warning("-Wnull-to-nonoptional")
#pragma clang diagnostic error "-Wnull-to-nonoptional"
#endif
#endif

/* Standard drag types need neither custom workspace nor callbacks.
 * Exercise both explicit and implicit null initialisation. */
const WimpDragBox standard_drag_box = {
    .drag_type = Wimp_DragBox_DragPoint,
    .workspace = 0,
    .draw = 0,
};

/* Entries without click-show objects, submenus or help text are valid. */
const MenuTemplateEntry plain_menu_entry = {
    .text = "Entry",
    .click_show = 0,
};

/* Compile-time interface checks; runtime semantics are audited separately. */
void null_buffer_size_queries(void)
{
  int length;
  unsigned int unsigned_length;
  const int sizes[] = {0, 1, 4096, INT_MAX, -1};
  for (unsigned int i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
    int const size = sizes[i];
    (void)dcs_get_title(0, 0, 0, size, &length);
    (void)dcs_get_message(0, 0, 0, size, &length);
    (void)textarea_get_selection_text(0, 0, 0, 0, size, &unsigned_length);
    (void)textarea_get_text(0, 0, 0, 0, size, &length);
    (void)fileinfo_get_file_name(0, 0, 0, size, &length);
    (void)fileinfo_get_title(0, 0, 0, size, &length);
    (void)fontdbox_get_title(0, 0, 0, size, &length);
    (void)fontdbox_get_try_string(0, 0, 0, size, &length);
    (void)fontdbox_get_font(0, 0, 0, size, &length);
    (void)scale_get_title(0, 0, 0, size, &length);
    (void)menu_get_title(0, 0, 0, size, &length);
    (void)menu_get_help_message(0, 0, 0, size, &length);
    (void)menu_get_entry_help_message(0, 0, 0, 0, size, &length);
    (void)menu_get_entry_sprite(0, 0, 0, 0, size, &length);
    (void)menu_get_entry_text(0, 0, 0, 0, size, &length);
    (void)saveas_get_file_name(0, 0, 0, size, &length);
    (void)saveas_get_title(0, 0, 0, size, &length);
    (void)window_get_pointer(0, 0, 0, size, &length, 0, 0);
    (void)window_get_help_message(0, 0, 0, size, &length);
    (void)window_get_title(0, 0, 0, size, &length);
    (void)toolbox_get_template_name(0, 0, 0, size, &length);
    (void)quit_get_message(0, 0, 0, size, &length);
    (void)quit_get_title(0, 0, 0, size, &length);
    (void)printdbox_get_title(0, 0, 0, size, &length);
    (void)iconbar_get_help_message(0, 0, 0, size, &length);
    (void)iconbar_get_text(0, 0, 0, size, &length);
    (void)iconbar_get_sprite(0, 0, 0, size, &length);
    (void)scrolllist_get_item_text(0, 0, 0, 0, size, 0, &length);
    (void)gadget_get_icon_list(0, 0, 0, 0, size, &length);
    (void)gadget_get_help_message(0, 0, 0, 0, size, &length);
    (void)actionbutton_get_text(0, 0, 0, 0, size, &length);
    (void)optionbutton_get_label(0, 0, 0, 0, size, &length);
    (void)radiobutton_get_label(0, 0, 0, 0, size, &length);
    (void)displayfield_get_value(0, 0, 0, 0, size, &length);
    (void)writablefield_get_value(0, 0, 0, 0, size, &length);
    (void)draggable_get_sprite(0, 0, 0, 0, size, &length);
    (void)draggable_get_text(0, 0, 0, 0, size, &length);
    (void)button_get_value(0, 0, 0, 0, size, &length);
    (void)button_get_validation(0, 0, 0, 0, size, &length);
    (void)proginfo_get_uri(0, 0, 0, size, &length);
    (void)proginfo_get_title(0, 0, 0, size, &length);
    (void)proginfo_get_version(0, 0, 0, size, &length);
  }
}

/* Poll masks must preserve high bits, including when clearing a low bit. */
#if Wimp_Poll_SaveFPRegs != 0x1000000u
#error Wimp poll masks must be usable in preprocessing expressions
#endif
typedef char poll_fp_bit_check[(Wimp_Poll_SaveFPRegs == 0x1000000u) ? 1 : -1];
typedef char poll_clear_null_check[
    ((~Wimp_Poll_NullMask & 0x1000000u) == 0x1000000u) ? 1 : -1];

void poll_masks(void)
{
    uint32_t mask = Wimp_Poll_UserMessageMask | Wimp_Poll_SaveFPRegs;
    (void)event_get_mask(&mask);
    (void)event_set_mask(mask);
}

_Optional _kernel_oserror *event_set_mask(uint32_t mask);
_Optional _kernel_oserror *event_get_mask(uint32_t *mask);
_Optional _kernel_oserror *wimp_poll(uint32_t mask, WimpPollBlock *block,
                                    int *pollword, int *event_code);
_Optional _kernel_oserror *wimp_pollidle(uint32_t mask, WimpPollBlock *block,
                                        int time, int *pollword, int *event_code);

/* Toolbox event codes, object classes and component IDs exceed 16-bit int.
 * Check that the types and the handler prototype can carry those values. */
const ObjectId large_object_id = 0x12345678;
const ObjectClass saveas_class = SaveAs_ObjectClass;
const ComponentId large_component_id = 0x82bc03;
const EventInterest saveas_interest = { SaveAs_AboutToBeShown, SaveAs_ObjectClass };
const ToolboxEventHeader saveas_header = {
    .event_code = SaveAs_AboutToBeShown,
    .flags = 0x80000000u,
};

ToolboxEventHandler check_toolbox_handler;
int check_toolbox_handler(int32_t event_code, ToolboxEvent *event,
                          IdBlock *id_block, void *handle)
{
    (void)event;
    (void)id_block;
    (void)handle;
    return event_code == SaveAs_AboutToBeShown;
}

/* A Wimp message action code may also exceed the range of a 16-bit int. */
const WimpMessage mode_change_message = {
    .hdr = {.action_code = Wimp_MModeChange},
};

static int check_wimp_message_handler(WimpMessage *message, void *handle)
{
    (void)handle;
    return message->hdr.action_code == Wimp_MModeChange;
}

/* Match the function signatures, not just calls that can narrow implicitly. */
typedef _Optional _kernel_oserror *MessageHandlerRegistration(
    int32_t msg_no, WimpMessageHandler *handler, void *handle);

MessageHandlerRegistration *register_message_handler = event_register_message_handler;
MessageHandlerRegistration *deregister_message_handler = event_deregister_message_handler;

void check_wimp_message_interfaces(void)
{
    static int32_t messages[] = { Wimp_MModeChange, Wimp_MQuit };
    static int32_t toolbox_events[] = { 0 };
    char name[] = "Test";
    int version, task;
    MessagesFD mfd;
    IdBlock idb;

    (void)wimp_initialise(310, name, messages, &version, &task);
    (void)wimp_add_messages(messages);
    (void)wimp_remove_messages(messages);
    (void)toolbox_initialise(0, 310, messages, toolbox_events, name,
                             &mfd, &idb, &version, &task, 0);
    (void)event_register_message_handler(Wimp_MModeChange,
                                         check_wimp_message_handler, &task);
    (void)event_deregister_message_handler(Wimp_MModeChange,
                                           check_wimp_message_handler, &task);
}

/* Both error structures must preserve positive and negative 32-bit values. */
typedef char kernel_error_number_width[
    sizeof(((_kernel_oserror *)0)->errnum) * CHAR_BIT == 32 ? 1 : -1];
typedef char toolbox_error_number_width[
    sizeof(((ToolboxErrorEvent *)0)->errnum) * CHAR_BIT == 32 ? 1 : -1];

const _kernel_oserror large_kernel_error = {.errnum = 0x80b633};
const ToolboxErrorEvent large_toolbox_error = {.errnum = 0x131c3};
const _kernel_oserror serious_kernel_error = {.errnum = INT32_MIN};
const ToolboxErrorEvent serious_toolbox_error = {.errnum = INT32_MIN};

int check_error_numbers(_kernel_oserror const *error,
                        ToolboxErrorEvent const *event)
{
    return error->errnum == 0x80b633 || error->errnum == INT32_MIN ||
           event->errnum == 0x131c3 || event->errnum == INT32_MIN;
}
