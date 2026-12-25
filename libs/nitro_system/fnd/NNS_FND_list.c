// mwcc: 1.2/sp3 -lang c99
// Based on pret/pokediamond's decompilation (NNS_FND_list.c)
// NitroSystem is built with mwcc 1.2, which emits functions in reverse source order.
#include "nnsys/fnd.h"

#define OBJ_TO_LINK(list, obj) ((NNSFndLink *)((u8 *)(obj) + (list)->offset))

// 0x021313d8
void NNS_FndInitList(NNSFndList *list, u16 offset) {
    list->headObject = NULL;
    list->tailObject = NULL;
    list->numObjects = 0;
    list->offset = offset;
}

// 0x021313ac
static void SetFirstObject(NNSFndList *list, void *object) {
    NNSFndLink *link = OBJ_TO_LINK(list, object);
    link->nextObject = NULL;
    link->prevObject = NULL;
    list->headObject = object;
    list->tailObject = object;
    list->numObjects++;
}

// 0x0213134c
void NNS_FndAppendListObject(NNSFndList *list, void *object) {
    if (list->headObject == NULL) {
        SetFirstObject(list, object);
    } else {
        NNSFndLink *link = OBJ_TO_LINK(list, object);
        link->prevObject = list->tailObject;
        link->nextObject = NULL;
        OBJ_TO_LINK(list, list->tailObject)->nextObject = object;
        list->tailObject = object;
        list->numObjects++;
    }
}

// 0x021312f0
void NNS_FndPrependListObject(NNSFndList *list, void *object) {
    if (list->headObject == NULL) {
        SetFirstObject(list, object);
    } else {
        NNSFndLink *link = OBJ_TO_LINK(list, object);
        link->prevObject = NULL;
        link->nextObject = list->headObject;
        OBJ_TO_LINK(list, list->headObject)->prevObject = object;
        list->headObject = object;
        list->numObjects++;
    }
}

// 0x0213127c
void NNS_FndInsertListObject(NNSFndList *list, void *where, void *object) {
    if (where == NULL) {
        NNS_FndAppendListObject(list, object);
    } else if (where == list->headObject) {
        NNS_FndPrependListObject(list, object);
    } else {
        NNSFndLink *link = OBJ_TO_LINK(list, object);
        void *prevObject = OBJ_TO_LINK(list, where)->prevObject;
        NNSFndLink *prevLink = OBJ_TO_LINK(list, prevObject);
        link->prevObject = prevObject;
        link->nextObject = where;
        prevLink->nextObject = object;
        OBJ_TO_LINK(list, where)->prevObject = object;
        list->numObjects++;
    }
}

// 0x02131214
void NNS_FndRemoveListObject(NNSFndList *list, void *object) {
    NNSFndLink *link = OBJ_TO_LINK(list, object);
    if (link->prevObject == NULL) {
        list->headObject = link->nextObject;
    } else {
        OBJ_TO_LINK(list, link->prevObject)->nextObject = link->nextObject;
    }
    if (link->nextObject == NULL) {
        list->tailObject = link->prevObject;
    } else {
        OBJ_TO_LINK(list, link->nextObject)->prevObject = link->prevObject;
    }
    link->prevObject = NULL;
    link->nextObject = NULL;
    list->numObjects--;
}

// 0x021311fc
void *NNS_FndGetNextListObject(NNSFndList *list, void *object) {
    if (object == NULL) {
        return list->headObject;
    }
    return OBJ_TO_LINK(list, object)->nextObject;
}

// 0x021311e8
void *NNS_FndGetPrevListObject(NNSFndList *list, void *object) {
    if (object == NULL) {
        return list->tailObject;
    }
    return OBJ_TO_LINK(list, object)->prevObject;
}
