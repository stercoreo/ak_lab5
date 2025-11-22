#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include "hello1.h" 

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Tsyhanenko Hryhorii");
MODULE_DESCRIPTION("Module 2: Parameter handler");

static uint hello_count = 1;
module_param(hello_count, uint, 0644);
MODULE_PARM_DESC(hello_count, "How many times to print Hello World");

static int __init hello2_init(void)
{
    int i;

    pr_info("hello2: Loading...\n");

    if (hello_count == 0 || (hello_count > 5 && hello_count <= 10)) {
        pr_warn("hello2: Warning: hello_count = %u. Continuing.\n", hello_count);
    }
    else if (hello_count > 10) {
        pr_err("hello2: Error: hello_count = %u is > 10. Aborting.\n", hello_count);
        return -EINVAL;
    }

    for (i = 0; i < hello_count; i++) {
        /* Виклик функції з hello1 */
        print_hello(i + 1); 
    }

    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("hello2: Unloaded.\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
