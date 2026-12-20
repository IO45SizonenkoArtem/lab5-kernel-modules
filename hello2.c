// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include "hello1.h"

MODULE_AUTHOR("Artem Sizonenko <IO-45>");
MODULE_DESCRIPTION("Hello2 module: parameter handling and caller (Lab 5)");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to call print_hello()");

static int __init hello2_init(void)
{
	unsigned int i;
	int ret;

	if (count == 0 || (count >= 5 && count <= 10)) {
		pr_warn("hello2: count=%u (0 or between 5 and 10)\n", count);
	} else if (count > 10) {
		pr_err("hello2: count=%u > 10, invalid parameter\n", count);
		return -EINVAL;
	}

	for (i = 0; i < count; i++) {
		ret = print_hello();
		if (ret)
			return ret;
	}

	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
