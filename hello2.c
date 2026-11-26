// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_AUTHOR("Serhiy Stetsyna");
MODULE_DESCRIPTION("Lab 5: hello2 module");
MODULE_LICENSE("GPL");

static uint hello_count = 1;
module_param(hello_count, uint, 0644);
MODULE_PARM_DESC(hello_count, "Number of times to call print_hello()");

static int __init hello2_init(void)
{
	unsigned int i;

	if (hello_count == 0 || (hello_count >= 5 && hello_count <= 10)) {
		pr_warn("hello2: warning - hello_count is %u (0 or between 5 and 10)\n",
			hello_count);
	} else if (hello_count > 10) {
		pr_err("hello2: error - hello_count (%u) is greater than 10!\n",
		       hello_count);
		return -EINVAL;
	}

	for (i = 0; i < hello_count; i++)
		print_hello();

	pr_info("hello2: module loaded\n");
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
