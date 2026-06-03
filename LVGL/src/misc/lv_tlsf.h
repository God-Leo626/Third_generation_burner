#include "../lv_conf_internal.h"
#if LV_MEM_CUSTOM == 0

#ifndef LV_TLSF_H
#define LV_TLSF_H

/*
** Two Level Segregated Fit memory allocator, version 3.1.
** Written by Matthew Conte
**  http://tlsf.baisoku.org
**
** Based on the original documentation by Miguel Masmano:
**  http://www.gii.upv.es/tlsf/main/docs
**
** This implementation was written to the specification
** of the document, therefore no GPL restrictions apply.
**
** Copyright (c) 2006-2016, Matthew Conte
** All rights reserved.
**
** Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are met:
**     * Redistributions of source code must retain the above copyright
**       notice, this list of conditions and the following disclaimer.
**     * Redistributions in binary form must reproduce the above copyright
**       notice, this list of conditions and the following disclaimer in the
**       documentation and/or other materials provided with the distribution.
**     * Neither the name of the copyright holder nor the
**       names of its contributors may be used to endorse or promote products
**       derived from this software without specific prior written permission.
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
** ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
** WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL MATTHEW CONTE BE LIABLE FOR ANY
** DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
** (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
** LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
** ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
** SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/
// TLSF一二级索引表
//     \SL     0             1             2             3             4            ...      (MAXn = 2^(SL_INDEX_COUNT_LOG2-1))(二级颗粒度:SL_INDEX_COUNT_LOG2)
//    FL\-----------------------------------------------------------------------------------------------------
//     31|2^31+0*2^25  | 2^31+1*2^25 | 2^31+2*2^25 | 2^31+3*2^25 | 2^31+4*2^25 | 2^31+9*2^25 | 2^31+n*2^25 |    0000 0000 0000 0000B = 无空闲块
//      .|                                                                                                 |    
//      .|     ...     |      ...    |      ...    |      ...    |      ...    |      ...    |      ...    |    ......
//      .|                                                                                                 |    
//     16|2^16+0*2^11  | 2^16+1*2^11 | 2^16+2*2^11 | 2^16+3*2^11 | 2^16+4*2^11 | 2^16+9*2^11 | 2^16+n*2^11 |    0000 0000 0000 0000B = 无空闲块
//      .|                                                                                                 |    
//      .|     ...     |      ...    |      ...    |      ...    |      ...    |      ...    |      ...    |    ......
//      .|                                                                                                 |    
//      9|     512     |      528    |      544    |      560    |      576    |      ...    | 2^6+n*2^4   |    0100 0000 0000 0000B = 528-544 区间有空闲块
//      8|     256     |      264    |      272    |      280    |      288    |      ...    | 2^6+n*2^3   |    0001 0100 0000 0000B = 280-288 & 296-304 区间有空闲块
//      7|     128     |      132    |      136    |      140    |      144    |      ...    | 2^7+n*2^2   |    1100 0100 0000 0000B = 128-132 & 132-136 & 148-152 区间有空闲块
//    2^n|  MAXn = FL_INDEX_MAX; MINn = FL_INDEX_SHIFT;(一级索引数量： FL_INDEX_COUNT = FL_INDEX_MAX - FL_INDEX_SHIFT + 1)
//       |  Ex:when LV_MEM_SIZE == 48K
//       |          FL_INDEX_MAX = 16
//       |          FL_INDEX_SHIFT = ((SL_INDEX_COUNT_LOG2 = 5) + (ALIGN_SIZE_LOG2 = 2));
 
//     上表中：各级取值范围例似2^7+n*2^2式子中，2^7是该二级区间范围的起始值，
//             n*2^2表明各个区间，n最大为MAXn = (2^SL_INDEX_COUNT_LOG2)-1，
//             SL_INDEX_COUNT_LOG2为二级链表的颗粒度，既把二级整级范围划分为多少等分，其取值是一个经验值，32位MCU中通常取4/5，既16份/32份
//             以SL_INDEX_COUNT_LOG2 = 5为例，划分为32等份，一级索引2^7范围128-256，每份为128/32 = 4，既2^2
 
//     一级索引： fl_bitmap                 = fl_bitmap中的每个bit记录每级二级链表中是否有空闲块，1=对应二级列表中有空闲块，0=对应整个二级列表范围内都被使用
//                                         Ex:基于上述LV_MEM_SIZE = 48K时的参数举例，fl_bitmap = 00 0000 1010B
//                                             表明在2^8 & 2^9两个二级链表中有空闲块
//     二级索引： sl_bitmap[FL_INDEX_COUNT] = sl_bitmap[n]记录二级链表中哪个区间有空闲块, n的最大值MAXn = FL_INDEX_COUNT - 1, n = 0时sl_bitmap[0]表述2^FL_INDEX_SHIFT这一级
//                                         Ex:基于上述LV_MEM_SIZE = 48K时的参数举例，sl_bitmap[1] = 0000 0000 0000 0000 0000 0000 0010 0010B
//                                             表明在2^8这一级链表中有两个细分区间上有空闲块分别是528-544区间和592-608区间
//     根据内存块大小将内存块插入对应链表中，计算一二级索引Index(fl,sl):
//         1.计算内存块大小size的最高位1所在index
//         2.index 右移 FL_INDEX_SHIFT 既得一级链表索引
//         3.计算二级链表索引的公式： (((size - 2^fl)*2^SL_INDEX_COUNT_LOG2) / 2^fl) = (size - 2^fl)/(2^fl/2^SL_INDEX_COUNT_LOG2)、 = (size - 2^fl)/2(fl-SL_INDEX_COUNT_LOG2)
                                                                           
#include <stddef.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* lv_tlsf_t: a TLSF structure. Can contain 1 to N pools. */
/* lv_pool_t: a block of memory that TLSF can manage. */
typedef void * lv_tlsf_t;
typedef void * lv_pool_t;

/* Create/destroy a memory pool. */
lv_tlsf_t lv_tlsf_create(void * mem);
lv_tlsf_t lv_tlsf_create_with_pool(void * mem, size_t bytes);
void lv_tlsf_destroy(lv_tlsf_t tlsf);
lv_pool_t lv_tlsf_get_pool(lv_tlsf_t tlsf);

/* Add/remove memory pools. */
lv_pool_t lv_tlsf_add_pool(lv_tlsf_t tlsf, void * mem, size_t bytes);
void lv_tlsf_remove_pool(lv_tlsf_t tlsf, lv_pool_t pool);

/* malloc/memalign/realloc/free replacements. */
void * lv_tlsf_malloc(lv_tlsf_t tlsf, size_t bytes);
void * lv_tlsf_memalign(lv_tlsf_t tlsf, size_t align, size_t bytes);
void * lv_tlsf_realloc(lv_tlsf_t tlsf, void * ptr, size_t size);
void lv_tlsf_free(lv_tlsf_t tlsf, const void * ptr);

/* Returns internal block size, not original request size */
size_t lv_tlsf_block_size(void * ptr);

/* Overheads/limits of internal structures. */
size_t lv_tlsf_size(void);
size_t lv_tlsf_align_size(void);
size_t lv_tlsf_block_size_min(void);
size_t lv_tlsf_block_size_max(void);
size_t lv_tlsf_pool_overhead(void);
size_t lv_tlsf_alloc_overhead(void);

/* Debugging. */
typedef void (*lv_tlsf_walker)(void * ptr, size_t size, int used, void * user);
void lv_tlsf_walk_pool(lv_pool_t pool, lv_tlsf_walker walker, void * user);
/* Returns nonzero if any internal consistency check fails. */
int lv_tlsf_check(lv_tlsf_t tlsf);
int lv_tlsf_check_pool(lv_pool_t pool);

#if defined(__cplusplus)
};
#endif

#endif /*LV_TLSF_H*/

#endif /* LV_MEM_CUSTOM == 0 */
