/* libparted - a library for manipulating disk partitions
    Copyright (C) 1999-2014, 2019-2023, 2026 Free Software Foundation, Inc.

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef PED_ARCH_LINUX_DM_H_INCLUDED
#define PED_ARCH_LINUX_DM_H_INCLUDED

#include <parted/parted.h>
#include <stdbool.h>

/* What linux-dm.c, a library that linux.c opens, does for it.  */
struct linux_dm_functions {
        void (*init) (void);
        int (*maptype) (PedDevice *dev);
        int (*is_dmraid_device) (const char *devpath);
        int (*is_part) (const char *path);
        char *(*canonical_path) (PedDevice const *dev);
        int (*add_partition) (PedDisk *disk, const PedPartition *part);
        int (*remove_partition) (PedDisk *disk, int partno);
        int (*resize_partition) (PedDisk *disk, const PedPartition *part);
        bool (*get_partition_start_and_length) (PedPartition const *part,
                                                unsigned long long *start,
                                                unsigned long long *length);
};

extern struct linux_dm_functions const linux_dm_functions;

/* What it calls in linux.c.  */
extern int linux_is_dm_major (int major);
extern char *linux_device_get_part_path (PedDevice const *dev, int num);

#endif /* PED_ARCH_LINUX_DM_H_INCLUDED */
