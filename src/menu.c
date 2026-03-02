#include "menu.h"

#include <stdio.h>
#include <string.h>

static const char *menu_list[] = {
    "  0. Show current settings",
    "  1. Set S1 Setup type",
    "  2. Set Attach Mobile Identity",
    "  4. Set Session type",
    " 10. Toggle Process Paging",
    " 11. Toggle SMS Additional Update Type",
    " 15. S1 Setup (simulated)",
    " 20. Attach (simulated)",
    " 21. Detach (simulated)",
    " 99. Clear Log",
    "  Q. Quit",
};

static void cycle_s1_type(session_t *session) {
    session->s1_type = (s1_type_t)((session->s1_type + 1) % 3);
    session_add_log(session, "S1 Setup type -> %s", s1_type_str(session->s1_type));
}

static void cycle_identity(session_t *session) {
    session->identity = (mobile_identity_t)((session->identity + 1) % 3);
    session_add_log(session, "Attach Mobile Identity -> %s", identity_type_str(session->identity));
}

static void cycle_session_type(session_t *session) {
    session->session_type = (session_type_t)((session->session_type + 1) % 3);
    session_add_log(session, "Session Type -> %s", session_type_str(session->session_type));
}

void print_menu(const session_t *session) {
    printf("\033[2J\033[H");
    printf("eNB S1 Emulator (C implementation)\n");
    printf("============================================\n");
    for (size_t i = 0; i < sizeof(menu_list) / sizeof(menu_list[0]); ++i) {
        printf("%s\n", menu_list[i]);
    }
    printf("\nCurrent settings:\n");
    printf("  ENB IP: %s\n", session->enb_ip);
    printf("  MME IP: %s\n", session->mme_ip);
    printf("  S1 Type: %s\n", s1_type_str(session->s1_type));
    printf("  Identity: %s\n", identity_type_str(session->identity));
    printf("  Session Type: %s\n", session_type_str(session->session_type));
    printf("  Process Paging: %s\n", session->process_paging ? "true" : "false");
    printf("  SMS Update Type: %s\n", session->sms_update_type ? "true" : "false");

    printf("\nLog:\n");
    size_t start = session->log_count > 12 ? session->log_count - 12 : 0;
    for (size_t i = start; i < session->log_count; ++i) {
        printf("  - %s\n", session->logs[i]);
    }
    printf("\nOption: ");
    fflush(stdout);
}

bool process_command(session_t *session, const char *input) {
    if (strcmp(input, "q") == 0 || strcmp(input, "Q") == 0) {
        return false;
    }
    if (strcmp(input, "0") == 0) {
        session_add_log(session, "Current settings displayed");
    } else if (strcmp(input, "1") == 0) {
        cycle_s1_type(session);
    } else if (strcmp(input, "2") == 0) {
        cycle_identity(session);
    } else if (strcmp(input, "4") == 0) {
        cycle_session_type(session);
    } else if (strcmp(input, "10") == 0) {
        session->process_paging = !session->process_paging;
        session_add_log(session, "Process Paging -> %s", session->process_paging ? "true" : "false");
    } else if (strcmp(input, "11") == 0) {
        session->sms_update_type = !session->sms_update_type;
        session_add_log(session, "SMS Additional Update Type -> %s", session->sms_update_type ? "true" : "false");
    } else if (strcmp(input, "15") == 0) {
        session_add_log(session, "S1 Setup sent to MME %s (simulated)", session->mme_ip);
    } else if (strcmp(input, "20") == 0) {
        session_add_log(session, "Attach requested for IMSI %s (simulated)", session->imsi);
    } else if (strcmp(input, "21") == 0) {
        session_add_log(session, "Detach requested for IMSI %s (simulated)", session->imsi);
    } else if (strcmp(input, "99") == 0) {
        session_clear_log(session);
        session_add_log(session, "Log cleared");
    } else {
        session_add_log(session, "Unknown command: %s", input);
    }
    return true;
}
