// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include "hello1.h"

MODULE_AUTHOR("Serhiy Stetsyna");
MODULE_DESCRIPTION("Lab 5: hello1 module");
MODULE_LICENSE("GPL");

struct event_time_entry {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(event_list_head);

void print_hello(void)
{
	struct event_time_entry *entry;

	entry = kmalloc(sizeof(*entry), GFP_KERNEL);
	if (!entry) {
		pr_err("hello1: failed to allocate memory\n");
		return;
	}

	entry->time_before = ktime_get();
	pr_info("Hello, world!\n");
	entry->time_after = ktime_get();

	list_add_tail(&entry->list, &event_list_head);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct event_time_entry *entry, *tmp;
	s64 duration_ns;

	list_for_each_entry_safe(entry, tmp, &event_list_head, list) {
		duration_ns = ktime_to_ns(ktime_sub(entry->time_after,
						    entry->time_before));
		pr_info("hello1: print duration: %lld ns\n", duration_ns);
		list_del(&entry->list);
		kfree(entry);
	}

	pr_info("hello1: module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
