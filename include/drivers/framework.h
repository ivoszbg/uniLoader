/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Drivers registration framework
 * Copyright (c) 2024, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 */
#ifndef DRIVERS_FRAMEWORK_H_
#define DRIVERS_FRAMEWORK_H_

#include <lib/debug.h>
#include <stddef.h>

struct device {
	const char *driver_name;
	void *plat_data;
	const char *label;
};

struct driver {
	const char *name;
	int (*probe)(const struct device *dev);
};

#define DRIVER_REGISTER(_name, _probe_fn)				\
	static const struct driver __uniloader_drv_##_probe_fn		\
		__attribute__((used, section(".uniloader_drivers"),	\
			       aligned(__alignof__(struct driver)))) = {\
			.name = (_name),				\
			.probe = (_probe_fn),				\
		}

#define dev_emerg(dev, fmt, ...) \
	printk(KERN_EMERG, "%s (%s): " fmt, (dev)->driver_name, (dev)->label, ##__VA_ARGS__)

#define dev_alert(dev, fmt, ...) \
	printk(KERN_ALERT, "%s (%s): " fmt, (dev)->driver_name, (dev)->label, ##__VA_ARGS__)

#define dev_crit(dev, fmt, ...) \
	printk(KERN_CRIT, "%s (%s): " fmt, (dev)->driver_name, (dev)->label, ##__VA_ARGS__)

#define dev_err(dev, fmt, ...) \
	printk(KERN_ERR, "%s (%s): " fmt, (dev)->driver_name, (dev)->label, ##__VA_ARGS__)

#define dev_warn(dev, fmt, ...) \
	printk(KERN_WARNING, "%s (%s): " fmt, (dev)->driver_name, (dev)->label, ##__VA_ARGS__)

#define dev_notice(dev, fmt, ...) \
	printk(KERN_NOTICE, "%s (%s): " fmt, (dev)->driver_name, (dev)->label, ##__VA_ARGS__)

#define dev_info(dev, fmt, ...) \
	printk(KERN_INFO, "%s (%s): " fmt, (dev)->driver_name, (dev)->label, ##__VA_ARGS__)

#define dev_dbg(dev, fmt, ...) \
	printk(KERN_DEBUG, "%s (%s): " fmt, (dev)->driver_name, (dev)->label, ##__VA_ARGS__)

const struct driver *driver_find(const char *name);
void driver_probe_all(const struct device *devices, size_t count);

#endif /* DRIVERS_FRAMEWORK_H_ */
