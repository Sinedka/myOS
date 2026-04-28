#include <stdlib.h>

int main() {
    return system(
        "qemu-system-x86_64 "
        "-cdrom myos.iso "
        "-serial stdio "
        "-no-reboot "
        "-no-shutdown"
    );
}
