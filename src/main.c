#include <stdio.h>
#include "kv.h"

int main(){
    kv_t *table = kv_init(1024);
    printf("%p\n", table);
    printf("%ld\n", table -> capacity);

    kv_put(table, "hehe", "haha");
    kv_put(table, "hee", "hoho");
    kv_put(table, "lala", "hoho");
    char *val = kv_get(table, "hehe");
    char *val2 = kv_get(table, "lala");
    char *val3 = kv_get(table, "should_return_NULL");
    printf("%s\n%s\n%s\n", val, val2, val3 ? val3 : "(null)");
}
