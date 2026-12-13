#include <sys/io.h>
#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <sys/memory.h>
#include <sys/task.h>
#include <sys/kernfns.h>
#include <sys/sysfs.h>
#include <stdlib.h>

#include <gwos/vfs.h>
#include "hooks.h"

#define REGION_SIZE 0x40000

int break_fs(struct VFS_Inode *inode){
    struct VFS_RootInterface *interface = inode->interface;
    printf("/%c - %s\n", interface->drive == NULL ? interface->vfsLetter : interface->drive->identity, interface->fs_label);
    if(interface->drive != NULL && interface->drive->identity == 'A'){
        interface->fs_listDirectory = NULL;
    }
}

int main(int argc, char **argv){
    if(hooks_load()){
        printf("Error getting kernel hooks!\n");
        return 1;
    }

    int vfs_numRoots = vfs_meta_countRoot();
    int idx = 0;
    for(int i = 0; i < vfs_numRoots; i++){
        struct VFS_Inode *root;
        vfs_meta_getRoot(i, &root);
        idx = break_fs(root);
    }
    return 0;
}