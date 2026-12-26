// SPDX-License-Identifier: Dual BSD/GPL
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/errno.h>

MODULE_AUTHOR("Daryna Chubareva");
MODULE_DESCRIPTION("Hello, world in Linux Kernel Training");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of times to print 'Hello, world!'");

struct hello_event {
	struct list_head list;
	ktime_t time;
};

static LIST_HEAD(hello_list);

static int __init hello_init(void)
{
	unsigned int i;
	struct hello_event *entry;
	struct hello_event *tmp;

	if (count > 10) {
		pr_err("hello: count=%u is greater than 10\n", count);
		return -EINVAL;
	}

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("hello: count=%u is 0 or between 5 and 10\n", count);

	for (i = 0; i < count; i++) {
		entry = kmalloc(sizeof(*entry), GFP_KERNEL);
		if (!entry)
			goto err_free;

		entry->time = ktime_get();
		list_add_tail(&entry->list, &hello_list);
		pr_info("Hello, world!\n");
	}

	return 0;

err_free:
	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		list_del(&entry->list);
		kfree(entry);
	}
	return -ENOMEM;
}

static void __exit hello_exit(void)
{
	struct hello_event *entry;
	struct hello_event *tmp;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		pr_info("hello: event time = %lld ns\n",
			(long long)ktime_to_ns(entry->time));
		list_del(&entry->list);
		kfree(entry);
	}
}

module_init(hello_init);
module_exit(hello_exit);
