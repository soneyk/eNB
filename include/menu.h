#ifndef MENU_H
#define MENU_H

#include "session.h"

void print_menu(const session_t *session);
bool process_command(session_t *session, const char *input);

#endif
