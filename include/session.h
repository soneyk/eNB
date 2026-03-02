#ifndef SESSION_H
#define SESSION_H

#include <stdbool.h>
#include <stddef.h>

#define LOG_CAPACITY 100
#define LOG_LINE_SIZE 160

typedef enum {
    S1_4G = 0,
    S1_NBIOT,
    S1_BOTH,
} s1_type_t;

typedef enum {
    ID_IMSI = 0,
    ID_GUTI,
    ID_IMEI,
} mobile_identity_t;

typedef enum {
    SESSION_4G = 0,
    SESSION_NBIOT,
    SESSION_5G,
} session_type_t;

typedef struct {
    char enb_ip[64];
    char mme_ip[64];
    char gateway_ip[64];
    char imsi[32];
    char imei[32];
    char plmn[16];

    s1_type_t s1_type;
    mobile_identity_t identity;
    session_type_t session_type;
    bool process_paging;
    bool sms_update_type;

    char logs[LOG_CAPACITY][LOG_LINE_SIZE];
    size_t log_count;
} session_t;

void session_init(session_t *session);
void session_add_log(session_t *session, const char *fmt, ...);
void session_clear_log(session_t *session);

const char *s1_type_str(s1_type_t value);
const char *identity_type_str(mobile_identity_t value);
const char *session_type_str(session_type_t value);

#endif
