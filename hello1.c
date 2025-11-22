#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include "hello1.h" 

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Tsyhanenko Hryhorii");
MODULE_DESCRIPTION("Module 1: List manager and printer");

struct hello_event {
    struct list_head list;
    ktime_t time_start;
    ktime_t time_end;
};

static LIST_HEAD(hello_list_head);

void print_hello(unsigned int current_idx)
{
    struct hello_event *new_node;

    /* 1. Виділення пам'яті */
    new_node = kmalloc(sizeof(*new_node), GFP_KERNEL);
    if (!new_node) {
        pr_err("hello1: Failed to allocate memory\n");
        return;
    }

    /* 2. Час ДО друку */
    new_node->time_start = ktime_get();

    /* 3. Друк */
    pr_info("Hello, world! (call %u)\n", current_idx);

    /* 4. Час ПІСЛЯ друку */
    new_node->time_end = ktime_get();

    /* 5. Додавання у список */
    list_add_tail(&new_node->list, &hello_list_head);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
    pr_info("hello1: Module loaded. Ready to print.\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    struct hello_event *entry, *tmp;
    s64 duration;

    pr_info("hello1: Unloading module. Printing durations...\n");

    list_for_each_entry_safe(entry, tmp, &hello_list_head, list) {
        duration = ktime_to_ns(ktime_sub(entry->time_end, entry->time_start));
        pr_info("hello1: Print operation took %lld ns\n", duration);
        list_del(&entry->list);
        kfree(entry);
    }
}

module_init(hello1_init);
module_exit(hello1_exit);
