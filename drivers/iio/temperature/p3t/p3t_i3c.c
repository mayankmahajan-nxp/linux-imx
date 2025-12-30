// SPDX-License-Identifier: GPL-2.0-only
/*
 * NXP P3T Family Temperature Sensor I3C Driver
 *
 * Copyright 2024-2026 NXP
 */
#include <linux/kernel.h>
#include <linux/mod_devicetable.h>
#include <linux/module.h>
#include <linux/i3c/device.h>
#include <linux/i3c/master.h>
#include <linux/slab.h>

#include "p3t.h"

static const struct i3c_device_id p3t_i3c_ids[] = {
	I3C_DEVICE(0x011B, 0x1529, (void *)P3T1085_ID),
	I3C_DEVICE(0x011B, 0x152B, (void *)P3TX03X_ID),
	{ /* sentinel */ },
};
MODULE_DEVICE_TABLE(i3c, p3t_i3c_ids);

static int p3t_i3c_probe(struct i3c_device *i3cdev)
{
	struct regmap *regmap;
	const struct i3c_device_id *id;
	struct regmap_config p3t_i3c_regmap_config = {
		.reg_bits = 8,
		.val_bits = 16,
	};

	id = i3c_device_match_id(i3cdev, p3t_i3c_ids);
	if (!id) {
		dev_err(&i3cdev->dev, "No matching device ID for i3c device\n");
		return -ENODEV;
	}

	regmap = devm_regmap_init_i3c(i3cdev, &p3t_i3c_regmap_config);
	if (IS_ERR(regmap)) {
		dev_err(&i3cdev->dev, "Failed to register i3c regmap %ld\n", PTR_ERR(regmap));
		return PTR_ERR(regmap);
	}

	return p3t_probe(&i3cdev->dev, 0, (enum p3t_hw_id)(uintptr_t)id->data, regmap);
}

static struct i3c_driver p3t_driver = {
	.driver = {
		.name = "p3t_i3c",
	},
	.probe = p3t_i3c_probe,
	.id_table = p3t_i3c_ids,
};
module_i3c_driver(p3t_driver);

MODULE_AUTHOR("Xiaoning Wang <xiaoning.wang@nxp.com>");
MODULE_AUTHOR("Mayank Mahajan <mayankmahajan.x@nxp.com>");
MODULE_DESCRIPTION("NXP p3t family temperature sensor i3c driver");
MODULE_LICENSE("GPL");
MODULE_IMPORT_NS(IIO_P3T);
