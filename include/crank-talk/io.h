#ifndef CRANK_TALK_IO_H
#define CRANK_TALK_IO_H

#include "object-model.h"

typedef struct crank_talk_Stdio_s crank_talk_Stdio_t;
typedef struct crank_talk_BinaryFileStream_s crank_talk_BinaryFileStream_t;

struct crank_talk_Stdio_s
{
    crank_talk_Object_t super;
};

struct crank_talk_BinaryFileStream_s
{
    crank_talk_Object_t super;
    crank_talk_oop_t handle;
};

CRANK_TALK_API crank_talk_ByteArray_t *crank_talk_io_readWholeFileAsByteArray(crank_talk_VMContext_t *context, const char *fileName, bool freeFileName);
CRANK_TALK_API crank_talk_String_t *crank_talk_io_readWholeFileAsString(crank_talk_VMContext_t *context, const char *fileName, bool freeFileName);

#endif // CRANK_TALK_IO_H