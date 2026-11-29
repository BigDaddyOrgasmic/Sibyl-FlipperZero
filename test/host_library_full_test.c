#include "sib_test.h"
#include "../helpers/sib_library.h"

#include <string.h>

#define FIELD_MAX 96

#ifndef COUNT_OF
#define COUNT_OF(a) (sizeof(a) / sizeof((a)[0]))
#endif

int main(void) {
    for(int cls = SibClassUnknown; cls < SibClassCount; cls++) {
        const char* text;
        const char* name = sib_class_name((SibClass)cls);
        const char* tagline = sib_class_tagline((SibClass)cls);
        test_assert(name && name[0], "class has a name");
        test_assert(tagline && tagline[0], "class has a tagline");
        test_assert(strlen(name) <= 32, "name fits a menu row");
        test_assert(strlen(tagline) <= FIELD_MAX, "tagline within budget");
        const SibClassEntry* entry = sib_class_entry((SibClass)cls);
        test_assert(entry != NULL, "entry exists");
        const char* fields[] = {entry->what, entry->how, entry->security, entry->limits};
        for(size_t i = 0; i < COUNT_OF(fields); i++) {
            text = fields[i];
            test_assert(text && text[0], "field is not empty");
            test_assert(strlen(text) <= FIELD_MAX, "field within budget");
        }
    }
    SibProtoInfo info;
    test_assert(sib_protocol_lookup("Princeton", &info), "protocol table still works");
    test_summary("library_full");
    return 0;
}
