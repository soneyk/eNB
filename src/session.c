#include "session.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

void session_init(session_t *session) {
    memset(session, 0, sizeof(*session));
    snprintf(session->enb_ip, sizeof(session->enb_ip), "127.0.0.1");
    snprintf(session->mme_ip, sizeof(session->mme_ip), "127.0.0.2");
    session->gateway_ip[0] = '\0';
    snprintf(session->imsi, sizeof(session->imsi), "001010000000001");
    snprintf(session->imei, sizeof(session->imei), "1234567890123456");
    snprintf(session->plmn, sizeof(session->plmn), "00101");
    session->s1_type = S1_4G;
    session->identity = ID_IMSI;
    session->session_type = SESSION_4G;
    session->process_paging = true;
    session->sms_update_type = false;
}

void session_add_log(session_t *session, const char *fmt, ...) {
    if (session->log_count == LOG_CAPACITY) {
        memmove(session->logs, session->logs + 1, (LOG_CAPACITY - 1) * LOG_LINE_SIZE);
        session->log_count = LOG_CAPACITY - 1;
    }

    va_list args;
    va_start(args, fmt);
    vsnprintf(session->logs[session->log_count], LOG_LINE_SIZE, fmt, args);
    va_end(args);
    session->log_count++;
}

void session_clear_log(session_t *session) {
    memset(session->logs, 0, sizeof(session->logs));
    session->log_count = 0;
}

const char *s1_type_str(s1_type_t value) {
    switch (value) {
        case S1_4G: return "4G";
        case S1_NBIOT: return "NBIOT";
        case S1_BOTH: return "BOTH";
    }
    return "UNKNOWN";
}

const char *identity_type_str(mobile_identity_t value) {
    switch (value) {
        case ID_IMSI: return "IMSI";
        case ID_GUTI: return "GUTI";
        case ID_IMEI: return "IMEI";
    }
    return "UNKNOWN";
}

const char *session_type_str(session_type_t value) {
    switch (value) {
        case SESSION_4G: return "4G";
        case SESSION_NBIOT: return "NBIOT";
        case SESSION_5G: return "5G";
    }
    return "UNKNOWN";
}
