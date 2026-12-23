#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <ctype.h>

int main() {
    int ch;

    void getUser() { char *user = getenv("USER"); if (user) { printf(" ..:::.        user   %s\n", user); } }
    void getOS() {
	FILE *os = popen(". /etc/os-release && echo \"$ID\"", "r");
	printf("    ..-==-     os     ");
	while((ch=fgetc(os)) !=EOF)
	    putchar(ch);
	pclose(os);
    }
    void getCpu() {
        FILE *cpu = popen("cat /proc/cpuinfo  | grep 'name' | uniq | awk -F' ' '{print $6}'", "r");
        printf("        .+#:   cpu    ");
        while((ch=fgetc(cpu)) !=EOF)
            putchar(tolower((unsigned char)ch));
        pclose(cpu);
    }
    void getMemory() {
        FILE *memorybytes = popen("awk '/MemTotal/ {print $2}' /proc/meminfo", "r");
        if (!memorybytes) return;

        int mem_kb = 0;
        if (fscanf(memorybytes, "%d", &mem_kb) == 1) {
            printf("         =@@   mem    %dgb\n", mem_kb / 1024 / 1024);
        }
        pclose(memorybytes);
    }
    void getHostname() { char hostname[HOST_NAME_MAX]; gethostname(hostname, sizeof(hostname)); if (hostname) { printf("      :+%@#:   host   %s\n", hostname); } }
    void getShell() { char *shell = getenv("SHELL"); if (shell) { printf(".:=+#@@%%*:     shell  %s\n", shell); } }
    void getTerm() { char *term = getenv("TERM"); if (term) { printf("#@@@#=:        term   %s\n", term); } }

    // put your wanted modules here, i dunno its more organized or something
    void run() {
        getUser();
	getOS();
	getCpu();
        getMemory();
        getHostname();
        getShell();
        getTerm();
    }

    run();
    return 0;
}
