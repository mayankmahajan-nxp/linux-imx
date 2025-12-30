// SPDX-License-Identifier: GPL-2.0-only
/*
 * NXP P3T Family Temperature Sensor Core Driver
 *
 * Copyright 2024-2026 NXP
 */
#include <linux/err.h>
#include <linux/i2c.h>
#include <linux/iio/iio.h>
#include <linux/iio/sysfs.h>
#include <linux/module.h>
#include <linux/bitops.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/limits.h>

#include "p3t.h"

static const char * const p3t_names[] = {
	[P3T1085_ID] = "p3t1085",
	[P3TX03X_ID] = "p3tx03x",
};

static int p3t_read_raw(struct iio_dev *indio_dev, struct iio_chan_spec const *channel,
			int *val, int *val2, long mask)
{
	struct p3t_data *data = iio_priv(indio_dev);
	int ret;

	switch (mask) {
	case IIO_CHAN_INFO_RAW:
		ret = regmap_read(data->regmap, P3T_REG_TEMP, val);
		if (ret < 0) {
			dev_err(data->dev, "Failed to read temperature register %d\n", ret);
			return ret;
		}
		*val = *val >> 4;
		return IIO_VAL_INT;

	default:
		return -EINVAL;
	}
}

static const struct iio_chan_spec p3t_channels[] = {
	{
		.type = IIO_TEMP,
		.info_mask_separate = BIT(IIO_CHAN_INFO_RAW),
	},
};

static const struct iio_info p3t_info = {
	.read_raw = p3t_read_raw,
};

int p3t_probe(struct device *dev, int irq, enum p3t_hw_id hw_id, struct regmap *regmap)
{
	struct iio_dev *iio_dev;
	struct p3t_data *data;
	int ret;

	iio_dev = devm_iio_device_alloc(dev, sizeof(*data));
	if (!iio_dev)
		return -ENOMEM;

	data = iio_priv(iio_dev);
	data->dev = dev;
	data->regmap = regmap;

	iio_dev->name = p3t_names[hw_id];
	iio_dev->modes = INDIO_DIRECT_MODE;
	iio_dev->info = &p3t_info;

	iio_dev->channels = p3t_channels;
	iio_dev->num_channels = ARRAY_SIZE(p3t_channels);

	ret = devm_iio_device_register(dev, iio_dev);
	if (ret)
		dev_err(dev, "Temperature sensor failed to probe %d\n", ret);
	else
		dev_info(dev, "Temperature sensor probed successfully\n");

	return ret;
}
EXPORT_SYMBOL_NS(p3t_probe, IIO_P3T);

MODULE_AUTHOR("Xiaoning Wang <xiaoning.wang@nxp.com>");
MODULE_AUTHOR("Mayank Mahajan <mayankmahajan.x@nxp.com>");
MODULE_DESCRIPTION("NXP P3T family temperature sensor core driver");
MODULE_LICENSE("GPL");
