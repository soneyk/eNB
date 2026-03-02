#include "menu.h"
#include "session.h"

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(const char *prog) {
    printf("Usage: %s [options]\n", prog);
    printf("  -i, --ip=ENB_IP            eNB Local IP Address\n");
    printf("  -m, --mme=MME_IP           MME IP Address\n");
    printf("  -g, --gateway_ip_address=GATEWAY_IP gateway IP Address\n");
    printf("  -I, --imsi=IMSI            IMSI (15 digits)\n");
    printf("  -E, --imei=IMEI            IMEI-SV (16 digits)\n");
    printf("  -o, --operator=PLMN        Operator MCC+MNC\n");
    printf("  -h, --help                 Show this help\n");
}

int main(int argc, char **argv) {
    session_t session;
    session_init(&session);

    static struct option long_options[] = {
        {"help", no_argument, NULL, 'h'},
        {"ip", required_argument, NULL, 'i'},
        {"mme", required_argument, NULL, 'm'},
        {"gateway_ip_address", required_argument, NULL, 'g'},
        {"imsi", required_argument, NULL, 'I'},
        {"imei", required_argument, NULL, 'E'},
        {"operator", required_argument, NULL, 'o'},
        {0, 0, 0, 0},
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "hi:m:g:I:E:o:", long_options, NULL)) != -1) {
        switch (opt) {
            case 'h':
                usage(argv[0]);
                return 0;
            case 'i':
                snprintf(session.enb_ip, sizeof(session.enb_ip), "%s", optarg);
                break;
            case 'm':
                snprintf(session.mme_ip, sizeof(session.mme_ip), "%s", optarg);
                break;
            case 'g':
                snprintf(session.gateway_ip, sizeof(session.gateway_ip), "%s", optarg);
                break;
            case 'I':
                snprintf(session.imsi, sizeof(session.imsi), "%s", optarg);
                break;
            case 'E':
                snprintf(session.imei, sizeof(session.imei), "%s", optarg);
                break;
            case 'o':
                snprintf(session.plmn, sizeof(session.plmn), "%s", optarg);
                break;
            default:
                usage(argv[0]);
                return 1;
        }
    }

    session_add_log(&session, "C emulator initialized");

    char input[32];
    bool running = true;
    while (running) {
        print_menu(&session);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            putchar('\n');
            break;
        }
        input[strcspn(input, "\r\n")] = '\0';
        if (input[0] == '\0') {
            continue;
        }
        running = process_command(&session, input);
    }

    printf("Bye.\n");
    return 0;
}
