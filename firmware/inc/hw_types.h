/******************************************************************************
 * File: inc/hw_types.h
 * Description: Hardware register access macro used by startup_ewarm.c
 ******************************************************************************/

#ifndef HW_TYPES_H_
#define HW_TYPES_H_

#include <stdint.h>

#define HWREG(x) (*((volatile uint32_t *)(x)))

#endif /* HW_TYPES_H_ */
