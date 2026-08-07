#include <pspkernel.h>
#include <pspdebug.h>
#include <pspnet.h>
#include <pspnet_apctl.h>
#include <pspnet_inet.h>
#include <pspwlan.h>
#include <psputility_netmodules.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspge.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>

PSP_MODULE_INFO("sakuraPresenceVSH", 0, 1, 1);

#define CONFIG_PATH "ms0:/seplugins/sakuraPresence.ini"

static char server_ip[64] = "192.168.1.100";
static int server_port = 1102;

static int str_equals_ignore_case(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        char c1 = *s1;
        char c2 = *s2;
        if (c1 >= 'A' && c1 <= 'Z') c1 += 32;
        if (c2 >= 'A' && c2 <= 'Z') c2 += 32;
        if (c1 != c2) return 0;
        s1++;
        s2++;
    }
    return (*s1 == '\0' && *s2 == '\0');
}

static int ascii2integer(const char *str) {
    int res = 0;
    while (*str >= '0' && *str <= '9') {
        res = res * 10 + (*str - '0');
        str++;
    }
    return res;
}

void loadConfig(void) {
    SceUID fd = sceIoOpen(CONFIG_PATH, PSP_O_RDONLY, 0777);
    if (fd < 0) return;

    char buf[512];
    memset(buf, 0, sizeof(buf));
    int bytesRead = sceIoRead(fd, buf, sizeof(buf) - 1);
    sceIoClose(fd);

    if (bytesRead <= 0) return;

    char *ptr = buf;
    while (*ptr != '\0') {
        while (*ptr == ' ' || *ptr == '\t' || *ptr == '\r' || *ptr == '\n') ptr++;

        if (*ptr == '\0') break;

        if (*ptr == '#' || *ptr == ';') {
            while (*ptr != '\0' && *ptr != '\n' && *ptr != '\r') ptr++;
            continue;
        }

        char key[32];
        int keylen = 0;
        while (*ptr != '\0' && *ptr != '=' && *ptr != ' ' && *ptr != '\t' && *ptr != '\r' && *ptr != '\n') {
            if (keylen < (int)sizeof(key) - 1) key[keylen++] = *ptr;
            ptr++;
        }
        key[keylen] = '\0';

        while (*ptr != '\0' && *ptr != '=') {
            if (*ptr == '\n' || *ptr == '\r') break;
            ptr++;
        }

        if (*ptr == '=') {
            ptr++;
            while (*ptr == ' ' || *ptr == '\t') ptr++;

            char val[64];
            int vallen = 0;
            while (*ptr != '\0' && *ptr != '\r' && *ptr != '\n') {
                if (vallen < (int)sizeof(val) - 1) val[vallen++] = *ptr;
                ptr++;
            }
            while (vallen > 0 && (val[vallen - 1] == ' ' || val[vallen - 1] == '\t')) {
                vallen--;
            }
            val[vallen] = '\0';

            if (str_equals_ignore_case(key, "server_ip") || str_equals_ignore_case(key, "ip")) {
                int i;
                for (i = 0; i < vallen && i < (int)sizeof(server_ip) - 1; i++) {
                    server_ip[i] = val[i];
                }
                server_ip[i] = '\0';
            } else if (str_equals_ignore_case(key, "server_port") || str_equals_ignore_case(key, "port")) {
                int parsed = ascii2integer(val);
                if (parsed > 0) server_port = parsed;
            }
        }
    }
}

int ensureNetworkReady(void) {
    int err;

    err = sceUtilityLoadNetModule(PSP_NET_MODULE_COMMON);
    if (err < 0 && err != (int)0x80110802) {
        return err;
    }

    err = sceUtilityLoadNetModule(PSP_NET_MODULE_INET);
    if (err < 0 && err != (int)0x80110802) {
        return err;
    }

    if ((err = sceNetInit(128 * 1024, 0x30, 0x1000, 0x30, 0x1000)) < 0) {
        return err;
    }

    if ((err = sceNetInetInit()) < 0) {
        return err;
    }

    if ((err = sceNetApctlInit(0x1800, 48)) < 0) {
        return err;
    }

    if ((err = sceNetApctlConnect(1)) < 0) {
        return err;
    }

    int lastState = -1;
    int retries = 0;
    while (retries++ < 100) {
        int state;
        sceNetApctlGetState(&state);
        if (state != lastState) {
            lastState = state;
        }
        if (state == 4) break;
        sceKernelDelayThread(100000);
    }

    if (lastState != 4) {
        return -1;
    }

    return 0;
}

void sendDashboardID(void) {
    int sock = sceNetInetSocket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        return;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(server_port);
    addr.sin_addr.s_addr = inet_addr(server_ip);

    const char* packet = "{\"dashboard\":true,\"id\":\"PSP\"}";

    sceNetInetSendto(sock, packet, strlen(packet), 0, (struct sockaddr*)&addr, sizeof(addr));

    sceNetInetClose(sock);
}

void cleanupNetwork(void) {
    sceNetApctlDisconnect();
    sceNetApctlTerm();
    sceNetInetTerm();
    sceNetTerm();
    sceUtilityUnloadNetModule(PSP_NET_MODULE_INET);
    sceUtilityUnloadNetModule(PSP_NET_MODULE_COMMON);
}

int sendThread(SceSize args, void *argp) {
    sceKernelDelayThread(3 * 1000000); 

    loadConfig();

    if (ensureNetworkReady() == 0) {
        sendDashboardID();
        cleanupNetwork();
    }

    sceKernelExitDeleteThread(0);
    return 0;
}

int module_start(SceSize args, void *argp) {
    int thid = sceKernelCreateThread("sakuraPresenceVSH", sendThread, 0x11, 0x4000, PSP_THREAD_ATTR_USER, NULL);
    if (thid >= 0) {
        sceKernelStartThread(thid, 0, NULL);
    }
    return 0;
}

int module_stop(SceSize args, void *argp) {
    return 0;
}
