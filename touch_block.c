#include <linux/input.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <string.h>

static int screen_off(void) {
    int f = open("/sys/class/backlight/panel0-backlight/brightness", O_RDONLY);
    if (f < 0) return -1;
    char buf[16] = {0};
    int r = read(f, buf, sizeof(buf) - 1);
    close(f);
    if (r <= 0) return -1;
    return (buf[0] == '0');
}

int main(int argc, char** argv) {
    int fd = open("/dev/input/event4", O_RDONLY);
    if (fd < 0) {
        perror("open");
        printf("\nusage: su -c %s &\n ", argv[0]);
        return 1;
    }
    if (ioctl(fd, EVIOCGRAB, (void *)1) < 0) {
        perror("grab");
        close(fd);
        return 1;
    }
    printf("grabbed\n");
    while (1) {
        sleep(1);
        if (screen_off() == 1) {
            printf("screen off\n");
            break;
        }
    }
    ioctl(fd, EVIOCGRAB, (void *)0);
    close(fd);
    return 0;
}
