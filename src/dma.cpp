#include "bus.hpp"
#include "dma.hpp"

void DMA::step() {
    if (!_dma_flag) {
        return;
    }
    /* gets dma data thru here */
    // FIXME:  do something here like this:
    uint8_t data = _bus->read8(_dma_addr + _dma_indx);
    _bus->write8(0xFE00 + _dma_indx, data);

    // FIXME: write to OAM here
    _dma_indx += 1;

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
uint8_t DMA::read(uint8_t data) {
    return _dma_data;
}

/* @brief: starts the dma transfer.
 * @param[in]: address for which
 * to start reading .
 * @return: void
 */
void DMA::write(uint8_t data) {
    /* returns early if dma is enabled */
    if ((data & 0xe0) == 0xe0) {
        data &= 0xdf;
    }
    _dma_addr = ((uint16_t)data) << 8;
    _dma_bus  = data;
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

/* @brief: setter to the bus object.
 * @param[in]: bus object.
 * @return: void.
 */
void DMA::set_bus(Bus* bus) {
    _bus = bus;
}
