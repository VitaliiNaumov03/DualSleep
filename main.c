#include "hidapi.h"

#define VENDOR_ID 0x054c
#define DUALSENSE_PRODUCT_ID 0x0ce6

void SendSleepReport(hid_device *const device){
    unsigned char report[64] = {0};
    
    report[0] = 0x02;
    report[1] = 0x8d;
    report[2] = 0x5b;
    report[11] = 0x05;
    report[22] = 0x05;

    hid_write(device, report, sizeof(report));
}

int main(void){
    hid_device *const device = hid_open(VENDOR_ID, DUALSENSE_PRODUCT_ID, NULL);
    if(!device) return -1;

    SendSleepReport(device);

    hid_close(device);
    return 0;
}