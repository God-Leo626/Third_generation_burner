/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-12-22 13:30:26
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-22 15:50:29
 * @FilePath: \1.third_generation_burner\USER\MODULE\BURN\BURN_FIR\BURN_ESP32_C3\burn_fir_ESP32_C3.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
// 烧录flash
// WP 、HOLD、SPIVCC 、3v3  引脚接3V3
// RST -- 接GND
// boot(可有可无)

// 正常启动 
// SPI_HD   一定要为高 
// SPI_WP  可以高也可以低（一般为高）    
// GPIO2 高电平
// GPIO8 高电平
// GPIO9(boot) 高电平

// 串口烧录
// GPIO2 高电平
// GPIO8 高电平
// GPIO9(boot) 低电平

#include "module_burn_fir.h"
#include "gpio.h"
#include "spi.h"


#define ESP32_PIN1_GPIO2_PIN       BURN_PIN16_GPIO2_PIN  
#define ESP32_PIN1_GPIO2_GPIO      BURN_PIN16_GPIO2_GPIO

#define ESP32_PIN2_VDD_SPI_PIN     BURN_PIN_19_20_POW_3V_PIN
#define ESP32_PIN2_VDD_SPI_GPIO    BURN_PIN_19_20_POW_3V_GPIO

#define ESP32_PIN3_PTC_PIN         BURN_PIN15_GPIO3_PIN
#define ESP32_PIN3_PTC_GPIO        BURN_PIN15_GPIO3_GPIO 
 
#define ESP32_PIN4_SPI_CTR_PIN     BURN_PIN10_SINGLE_DATA_PIN
#define ESP32_PIN4_SPI_CTR_GPIO    BURN_PIN10_SINGLE_DATA_GPIO 

#define ESP32_PIN5_BOOT_PIN        BURN_PIN12_BOOT_PIN
#define ESP32_PIN5_BOOT_GPIO       BURN_PIN12_BOOT_GPIO 

#define ESP32_PIN7_RST_PIN         BURN_PIN9_RST_PIN
#define ESP32_PIN7_RST_GPIO        BURN_PIN9_RST_GPIO 

#define ESP32_PIN9_GPIO8_PIN       BURN_PIN13_GPIO1_PIN
#define ESP32_PIN9_GPIO8_GPIO      BURN_PIN13_GPIO1_GPIO

#define ESP32_PIN10_SPI_CSO_PIN    BURN_PIN6_CS_PIN
#define ESP32_PIN10_SPI_CSO_GPIO   BURN_PIN6_CS_GPIO

#define ESP32_PIN12_SPI_MISO_PIN   BURN_PIN8_MISO_PIN
#define ESP32_PIN12_SPI_MISO_GPIO  BURN_PIN8_MISO_GPIO

#define ESP32_PIN14_SPI_MOSI_PIN   BURN_PIN7_MOSI_PIN
#define ESP32_PIN14_SPI_MOSI_GPIO  BURN_PIN7_MOSI_GPIO

#define ESP32_PIN16_SPI_CLK_PIN    BURN_PIN5_SCK_PIN
#define ESP32_PIN16_SPI_CLK_GPIO   BURN_PIN5_SCK_GPIO

#define ESP32_PIN19_DC_5V_PIN      BURN_PIN1_2_POW_5V_PIN
#define ESP32_PIN19_DC_5V_GPIO     BURN_PIN1_2_POW_5V_GPIO


static volatile uint8_t s_init_gpio_sign = 0;



static void prvInitESP32C3BurnInfo(void)
{
    if(s_init_gpio_sign == 0)
    {
        vGpioSetGpioModeOutPut(ESP32_PIN1_GPIO2_GPIO,ESP32_PIN1_GPIO2_PIN);
        vGpioSetGpioModeOutPut(ESP32_PIN2_VDD_SPI_GPIO,ESP32_PIN2_VDD_SPI_PIN);
        vGpioSetGpioModeOutPut(ESP32_PIN3_PTC_GPIO,ESP32_PIN3_PTC_PIN);
        vGpioSetGpioModeOutPut(ESP32_PIN4_SPI_CTR_GPIO,ESP32_PIN4_SPI_CTR_PIN);
        vGpioSetGpioModeOutPut(ESP32_PIN5_BOOT_GPIO,ESP32_PIN5_BOOT_PIN);
        vGpioSetGpioModeOutPut(ESP32_PIN7_RST_GPIO,ESP32_PIN7_RST_PIN);
        vGpioSetGpioModeOutPut(ESP32_PIN9_GPIO8_GPIO,ESP32_PIN9_GPIO8_PIN);
        vGpioSetGpioModeOutPut(ESP32_PIN10_SPI_CSO_GPIO,ESP32_PIN10_SPI_CSO_PIN);
        vGpioSetGpioModeOutPut(ESP32_PIN19_DC_5V_GPIO,ESP32_PIN19_DC_5V_PIN); 
        //初始化SPI
        vSpiBurnInit();
        s_init_gpio_sign = 1; 
    }
}









 void vBurnFirESP32C3BurnFirHandle(void)
 {
    prvInitESP32C3BurnInfo();
    if()
 }


