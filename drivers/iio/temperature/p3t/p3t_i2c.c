// SPDX-License-Identifier: GPL-2.0-only
/*
 * NXP P3T Family Temperature Sensor I2C Driver
 *
 * Copyright 2024-2026 NXP
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/i2c.h>
#include <linux/slab.h>

#include "p3t.h"

static const struct regmap_config p3t_i2c_regmap_config = {
	.reg_bits = 8,
	.val_bits = 16,
};

static int p3t_i2c_probe(struct i2c_client *client)
{
	enum p3t_hw_id hw_id;
	struct regmap *regmap = NULL;
	const void *of_data = NULL;

	/* Prefer OF match data (DT-first systems) */
	of_data = device_get_match_data(&client->dev);
	if (of_data) {
		hw_id = (enum p3t_hw_id)(uintptr_t)of_data;
	} else {
		/* Fall back to legacy I2C ID table */
		const struct i2c_device_id *id = i2c_client_get_device_id(client);

		if (!id) {
			dev_err(&client->dev, "No matching device ID for i2c device\n");
			return -ENODEV;
		}
		hw_id = (enum p3t_hw_id)id->driver_data;
	}

	regmap = devm_regmap_init_i2c(client, &p3t_i2c_regmap_config);
	if (IS_ERR(regmap)) {
		dev_err(&client->dev, "Failed to register i2c regmap %ld\n", PTR_ERR(regmap));
		return PTR_ERR(regmap);
	}

	return p3t_probe(&client->dev, client->irq, hw_id, regmap);
}

static const struct of_device_id p3t_i2c_of_match[] = {
	{ .compatible = "nxp,p3t1085", .data = (void *)(uintptr_t)P3T1085_ID },
	{ .compatible = "nxp,p3t1035", .data = (void *)(uintptr_t)P3TX03X_ID },
	{ .compatible = "nxp,p3t2030", .data = (void *)(uintptr_t)P3TX03X_ID },
	{ /* sentinel */ },
};
MODULE_DEVICE_TABLE(of, p3t_i2c_of_match);

static const struct i2c_device_id p3t_i2c_id_table[] = {
	{ "p3t1085", P3T1085_ID },
	{ "p3t1035", P3TX03X_ID },
	{ "p3t2030", P3TX03X_ID },
	{ /* sentinel */ },
};
MODULE_DEVICE_TABLE(i2c, p3t_i2c_id_table);

static struct i2c_driver p3t_driver = {
	.driver = {
		.name = "p3t_i2c",
		.of_match_table = p3t_i2c_of_match,
	},
	.probe = p3t_i2c_probe,
	.id_table = p3t_i2c_id_table,
};
module_i2c_driver(p3t_driver);

MODULE_AUTHOR("Xiaoning Wang <xiaoning.wang@nxp.com>");
MODULE_AUTHOR("Mayank Mahajan <mayankmahajan.x@nxp.com>");
MODULE_DESCRIPTION("NXP P3T family temperature sensor i2c driver");
MODULE_LICENSE("GPL");
MODULE_IMPORT_NS(IIO_P3T);
