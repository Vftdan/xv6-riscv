#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "fs.h"
#include "buf.h"

#define RAMDISK_BYTE_SIZE 1024000
struct disk_block {
  char bytes[BSIZE];
} *const ramdisk_blocks = (void*) 0xc0000000;

void
virtio_disk_init(void)
{
  kvmmap((uint64) ramdisk_blocks, (uint64) ramdisk_blocks, RAMDISK_BYTE_SIZE, PTE_R | PTE_W);
  sfence_vma();
}

void
virtio_disk_rw(struct buf *b, int write)
{
  if (write)
    ramdisk_blocks[b->blockno] = *(struct disk_block*) &b->data;
  else
    *(struct disk_block*) &b->data = ramdisk_blocks[b->blockno];
}

void
virtio_disk_intr()
{
}
