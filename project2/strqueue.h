#ifndef STRQUEUE_H
#define STRQUEUE_H

#ifdef __cplusplus
#include <iostream> // make sure, std::cerr is initialized
#include <cstddef> // c++ include for size_t
extern "C" {

namespace cxx {
#else
#include <stddef.h> // c include for size_t
#endif

unsigned long strqueue_new();

void strqueue_delete(unsigned long id);

size_t strqueue_size(unsigned long id);

void strqueue_insert_at(unsigned long id, size_t position, const char *str);

void strqueue_remove_at(unsigned long id, size_t position);

const char *strqueue_get_at(unsigned long id, size_t position);

void strqueue_clear(unsigned long id);

int strqueue_comp(unsigned long id1, unsigned long id2);

#ifdef __cplusplus
} // namespace
} // extern "C"
#endif

#endif // STRQUEUE_H