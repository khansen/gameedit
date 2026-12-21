#ifndef __NESOBJ_H__
#define __NESOBJ_H__

typedef struct {
    int pos;
    int type;
    nesobj *next;
} nesobj;

#endif  // __NESOBJ_H__
