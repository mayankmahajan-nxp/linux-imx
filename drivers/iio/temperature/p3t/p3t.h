/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * NXP P3T Family Temperature Sensor Driver Header
 *
 * Copyright 2024-2026 NXP
 */
#ifndef P3T_H
#define P3T_H

#include <linux/device.h>
#include <linux/regmap.h>

#define P3T_REG_TEMP		0x00
#define P3T_REG_CFGR		0x01
#define P3T_REG_LOW_LIM		0x02
#define P3T_REG_HIGH_LIM	0x03

#define P3T_RESOLUTION_UC	62500	/* micro-Celsius per LSB (0.0625°C) */

enum p3t_hw_id {
	P3T1085_ID,
	P3TX03X_ID,		/* NXP P3T family of p3t1035, p3t2030 */
};

struct p3t_data {
	struct device *dev;
	struct regmap *regmap;
};

/**
 * p3t_probe - Initialize NXP P3T family temperature sensor
 * @dev: Pointer to device structure
 * @irq: Interrupt number
 * @hw_id: Hardware ID from enum p3t_hw_id
 * @regmap: Register map for I2C/SPI access
 *
 * Return: 0 on success or a negative error code.
 */
int p3t_probe(struct device *dev, int irq, enum p3t_hw_id hw_id, struct regmap *regmap);

#endif /* P3T_H */
