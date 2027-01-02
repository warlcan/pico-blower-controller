#include "vfb_ctrl.h"

#define VFB_MCP_SPI spi0

static const uint8_t VFB_MCP_CMD_WRITE    = 0x11;
static const uint8_t VFB_MCP_CMD_SHUTDOWN = 0x21;
static const uint8_t VFB_MCP_DATA_DUMMY   = 0x00;
static const uint    VFB_MCP_SPI_CF       = 10000000;

static const uint8_t MCP_VALUE_MAP[100] = {
    0,   0,   0,   30,  60,  80,  100, 120, 135, 139,
    143, 149, 155, 160, 165, 170, 174, 178, 181, 185,
    188, 190, 193, 196, 198, 200, 202, 204, 206, 208,
    210, 211, 213, 214, 216, 217, 218, 219, 221, 222,
    223, 224, 225, 226, 227, 227, 228, 229, 230, 231,
    231, 232, 233, 233, 234, 235, 235, 236, 237, 237,
    238, 238, 239, 239, 240, 240, 241, 241, 241, 242,
    242, 243, 243, 243, 244, 244, 244, 245, 245, 245,
    246, 246, 246, 247, 247, 247, 248, 248, 248, 248,
    249, 249, 249, 249, 250, 251, 252, 253, 254, 255
};

static inline void spi_transmit(uint cs_gpio, spi_inst_t *spi, const uint8_t *src, size_t len) {
    gpio_put(cs_gpio, 0);
    spi_write_blocking(spi, src, len);
    gpio_put(cs_gpio, 1);
}

void vfb_ctrl_init(void) {
    spi_init(VFB_MCP_SPI, VFB_MCP_SPI_CF);
    gpio_set_function(VFB_MCP_PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(VFB_MCP_PIN_TX,  GPIO_FUNC_SPI);
    
    gpio_init(VFB_MCP_PIN_CS);
    gpio_set_dir(VFB_MCP_PIN_CS, GPIO_OUT); 
    gpio_put(VFB_MCP_PIN_CS, 1);

    gpio_init(VFB_PULL_VREF_PIN);
    gpio_disable_pulls(VFB_PULL_VREF_PIN);
}

void vfb_pullup_vref(void) {
    const uint8_t buf[2] = {VFB_MCP_CMD_SHUTDOWN, VFB_MCP_DATA_DUMMY};
    spi_transmit(VFB_MCP_PIN_CS, VFB_MCP_SPI, buf, sizeof(buf));
    gpio_pull_up(VFB_PULL_VREF_PIN);
}

void vfb_mcp_shutdown(void) {
    const uint8_t buf[2] = {VFB_MCP_CMD_SHUTDOWN, VFB_MCP_DATA_DUMMY};
    spi_transmit(VFB_MCP_PIN_CS, VFB_MCP_SPI, buf, sizeof(buf));
    gpio_disable_pulls(VFB_PULL_VREF_PIN);
}

void vfb_mcp_write(uint8_t value) {
    if (value > 99) value = 99;
    const uint8_t buf[2] = {VFB_MCP_CMD_WRITE, MCP_VALUE_MAP[value]};
    spi_transmit(VFB_MCP_PIN_CS, VFB_MCP_SPI, buf, sizeof(buf));
    gpio_disable_pulls(VFB_PULL_VREF_PIN);
}
