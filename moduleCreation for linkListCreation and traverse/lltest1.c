#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/types.h>
#include <linux/types.h>
#include <linux/vmalloc.h>

struct birthday {
    int day;
    int month;
    int year;
    struct list_head list;
};

static LIST_HEAD(birthday_list);

/* This function is called when the module is loaded. */
int simple_init(void)
{
       printk(KERN_INFO "Loading Module\n");
    int i=0;
for(i=0;i<5;i++){

    struct birthday *person;

    person = vmalloc (sizeof(*person));
    person->day=i;
    person->month=i*2;
    person->year=1000*i;
    INIT_LIST_HEAD(&person->list);

    list_add_tail(&person->list, &birthday_list);
}

    struct birthday *ptr;

    list_for_each_entry(ptr, &birthday_list,list){
    /*on each iteration ptr points*/
    /*to the next birthday struct*/
    printk(KERN_INFO "day:%d, month:%d, year: %d\n",
    ptr->day,
    ptr->month,
    ptr->year);
    }

       return 0;
}

/* This function is called when the module is removed. */
void simple_exit(void) {
    printk(KERN_INFO "Removing Module\n");

    struct birthday *ptr, *next;

    list_for_each_entry_safe(ptr,next,&birthday_list, list){
    /*on each iteration ptr points*/
    /*to the next birthday struct*/
    printk(KERN_INFO "day:%d, month:%d, year: %d\n",
    ptr->day,
    ptr->month,
    ptr->year);
    list_del(&ptr->list);
    vfree(ptr);
    }
}

/* Macros for registering module entry and exit points. */
module_init( simple_init );
module_exit( simple_exit );

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Simple Module");
MODULE_AUTHOR("mahdi");
