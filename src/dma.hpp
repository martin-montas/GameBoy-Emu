// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#ifndef _DMA_HPP__
#define _DMA_HPP__

#include <stdint.h>
#include "bus.hpp"

class Bus;
class DMA {
    Bus*    _bus;       /* pointer to bus object */
    int     _dma_count; /* Waits 2 cycles until dma transfer */
    uint8_t _dma_indx;  /* the index of the dma transfer */
  public:
    uint8_t  _dma_flag; /* is dma enabled */
    uint8_t  _dma_data; /* Last value written to dma */
    uint16_t _dma_addr; /* Holds the cuma is enabledrrent dma addr  */
    uint8_t  _dma_bus;

    DMA() {}
    /*
     * @brief: Does a single step on the dma transfer progression
     * @param[in]: single t cycle
     */
    void step();

    /*
     * @brief: reads the previous address given
     * to the dma
     * @return: the previous data given to dma.
     */
    uint8_t read(uint8_t data);

    /* @brief: starts the dma transfer.
     * @param[in]: address for which
     * to start reading .
     * @return: void
     */
    void write(uint8_t data);

    /* @brief: setter to the bus object.
     * @param[in]: bus object.
     * @return: void.
     */
    void set_bus(Bus* bus);
};

#endif // !_DMA_HPP__
