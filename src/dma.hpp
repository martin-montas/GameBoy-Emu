// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#ifndef _DMA_HPP__
#define _DMA_HPP__

#include <stdint.h>

class DMA {

    uint16_t _dma_addr;  /* Holds the cuma is enabledrrent dma addr  */
    int      _dma_count; /* Waits 2 cycles until dma transfer */
    uint8_t  _dma_data;  /* Last value written to dma */
    uint8_t  _dma_indx;  /* the index of the dma transfer */
    uint8_t  _dma_flag;  /* is dma enabled */

  public:
    inline DMA() {}
    /*
     * @brief: Does a single step on the dma transfer progression
     * @param[in]: single t cycle
     */
    inline void step(int cycle) {
        if (!_dma_flag) {
            return;
        }
        /* gets dma data thru here */
        uint8_t data = read8(_dma_addr + _dma_indx);
        write8(0xFE00 + _dma_indx, data);

        // FIXME: write to OAM here
        _dma_count += 1;

        /* terminates at the end of dma: at 160 */
        if (_dma_indx >= 160) {
            _dma_indx = 0;
            _dma_flag = false;
            _dma_addr = 0;
        }
    }

    /*
     * @brief: reads the previous address given
     * to the dma
     * @return: the previous data given to dma.
     */
    inline uint8_t read() {
        return _dma_data;
    }

    /* @brief: starts the dma transfer.
     * @param[in]: address for which
     * to start reading .
     * @return: void
     */
    inline void write(uint8_t data) {
        /* returns early if dma is enabled */
        if (_dma_flag) {
            return;
        }
        if (!_dma_flag) {
            _dma_flag  = true;
            _dma_indx  = 0;
            _dma_count = -2;
            _dma_data  = data;
            _dma_addr  = ((uint16_t)data) << 8;
        } else {
            _dma_count = -1;
        }
    }
};

#endif // !_DMA_HPP__
