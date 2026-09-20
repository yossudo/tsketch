/*
 * ts_wire.cpp
 *
 *  Created on: 2026/05/06
 *      Author: yoshi
 */

#include "ts_kernel.hpp"
#include "ts_wire.hpp"
#include "ts_log.h"
#include "ts_time.h"

static volatile bool s_i2c_done = false;
static volatile i2c_master_event_t s_i2c_event;

extern "C" void i2c_master_callback(i2c_master_callback_args_t *p_args)
{
    if (p_args) {
        s_i2c_event = p_args->event;
        s_i2c_done = true;
    }
}

TwoWire Wire;

TwoWire::TwoWire()
    : _address(0),
      _begun(false),
      _tx_len(0),
      _rx_len(0),
      _rx_index(0)
{
}

void TwoWire::begin()
{
    if (_begun) {
        return;
    }

    fsp_err_t err =
        R_IIC_MASTER_Open(&g_i2c_master0_ctrl,
                          &g_i2c_master0_cfg);

    if (err == FSP_SUCCESS) {
        _begun = true;
        TS_LOGD("WIRE", "I2C open success");
    } else {
        TS_LOGE("WIRE", "I2C open failed: %d", err);
    }
}

void TwoWire::beginTransmission(uint8_t address)
{
    _address = address;
    _tx_len = 0;
}

size_t TwoWire::write(uint8_t data)
{
    if (_tx_len >= sizeof(_tx_buf)) {
        return 0;
    }

    _tx_buf[_tx_len++] = data;
    return 1;
}

size_t TwoWire::write(const uint8_t *data, size_t quantity)
{
    size_t written = 0;

    for (size_t i = 0; i < quantity; i++) {
        written += write(data[i]);
    }

    return written;
}

uint8_t TwoWire::endTransmission()
{
    if (!_begun) {
        return 4;
    }

    fsp_err_t err;

    err = R_IIC_MASTER_SlaveAddressSet(
        &g_i2c_master0_ctrl,
        _address,
        I2C_MASTER_ADDR_MODE_7BIT);

    if (err != FSP_SUCCESS) {
        return 4;
    }

    s_i2c_done = false;

    err = R_IIC_MASTER_Write(
        &g_i2c_master0_ctrl,
        _tx_buf,
        _tx_len,
        false);

    if (err != FSP_SUCCESS) {
        return 4;
    }

    uint32_t start = millis();

    while (!s_i2c_done) {
        if ((uint32_t)(millis() - start) > 100) {
            return 4;
        }

        //delay(1);
        yield();
    }

    if (s_i2c_event == I2C_MASTER_EVENT_TX_COMPLETE) {
        return 0;
    }

    return 2;
}

#if 0
uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity)
{
    if (quantity > sizeof(_rx_buf)) {
        quantity = sizeof(_rx_buf);
    }

    _rx_len = 0;
    _rx_index = 0;

    fsp_err_t err = R_IIC_MASTER_SlaveAddressSet(
        &g_i2c_master0_ctrl,
        address,
        I2C_MASTER_ADDR_MODE_7BIT);

    if (err != FSP_SUCCESS) {
        return 0;
    }

    s_i2c_done = false;
    s_i2c_event = (i2c_master_event_t)0;

    err = R_IIC_MASTER_Read(&g_i2c_master0_ctrl,
                            _rx_buf,
                            quantity,
                            false);

    if (err != FSP_SUCCESS) {
        return 0;
    }

    uint32_t start = millis();

    while (!s_i2c_done) {
        if ((uint32_t)(millis() - start) > 100) {
            return 0;
        }
        yield();
    }

    /*
     * まずは切り分け。
     * FSP callback event の種類に依存せず、完了したら受信済み扱いにする。
     */
    _rx_len = quantity;
    _rx_index = 0;

    return _rx_len;
}
#else
uint8_t TwoWire::requestFrom(uint8_t address,
                             uint8_t quantity)
{
    if (quantity > sizeof(_rx_buf)) {
        quantity = sizeof(_rx_buf);
    }

    _rx_len = 0;
    _rx_index = 0;

    fsp_err_t err;

    err = R_IIC_MASTER_SlaveAddressSet(
        &g_i2c_master0_ctrl,
        address,
        I2C_MASTER_ADDR_MODE_7BIT);

    if (err != FSP_SUCCESS) {
        return 0;
    }

    s_i2c_done = false;

    err = R_IIC_MASTER_Read(
        &g_i2c_master0_ctrl,
        _rx_buf,
        quantity,
        false);

    if (err != FSP_SUCCESS) {
        return 0;
    }

    uint32_t start = millis();

    while (!s_i2c_done) {
        if ((uint32_t)(millis() - start) > 100) {
            return 0;
        }

        //delay(1);
        yield();
    }

    if (s_i2c_event == I2C_MASTER_EVENT_RX_COMPLETE) {
        _rx_len = quantity;
    }

    return _rx_len;
}
#endif

#if 1
int TwoWire::available()
{
    return (int)(_rx_len - _rx_index);
}
#else
int TwoWire::available()
{
    return (_rx_len - _rx_index);
}
#endif

int TwoWire::read()
{
    if (_rx_index >= _rx_len) {
        return -1;
    }

    return _rx_buf[_rx_index++];
}
