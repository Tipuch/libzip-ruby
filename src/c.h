#include <ruby/internal/static_assert.h>
#undef RBIMPL_STATIC_ASSERT0
#define RBIMPL_STATIC_ASSERT0 _Static_assert

#include <ruby.h>
#include <ruby/encoding.h>
#include <zip.h>
