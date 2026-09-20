/*
 * ts_wire.hpp
 *
 *  Created on: 2026/05/06
 *      Author: yoshi
 */

#ifndef TS_TS_WIRE_HPP_
#define TS_TS_WIRE_HPP_


#include <stdint.h>
#include "hal_data.h"

class TwoWire
{
public:
    TwoWire();

    void begin();
    void beginTransmission(uint8_t address);
    uint8_t endTransmission();
    size_t write(uint8_t data);
    size_t write(const uint8_t *data, size_t quantity);
    uint8_t requestFrom(uint8_t address, uint8_t quantity);
    int available();
    int read();

private:
    uint8_t _address;
    bool _begun;

    uint8_t _tx_buf[32];
    uint8_t _tx_len;

    uint8_t _rx_buf[32];
    uint8_t _rx_len;
    uint8_t _rx_index;

};

extern TwoWire Wire;



#endif /* TS_TS_WIRE_HPP_ */
