#include "../lv_conf_internal.h"
#if LV_MEM_CUSTOM == 0

#include <limits.h>
#include "lv_tlsf.h"
#include "lv_mem.h"
#include "lv_log.h"
#include "lv_assert.h"

#undef  printf
#define printf LV_LOG_ERROR

#define TLSF_MAX_POOL_SIZE LV_MEM_SIZE

#if !defined(_DEBUG)
    #define _DEBUG 0
#endif

#if defined(__cplusplus)
    #define tlsf_decl inline
#else
    #define tlsf_decl static
#endif

/*
** Architecture-specific bit manipulation routines.
**
** TLSF achieves O(1) cost for malloc and free operations by limiting
** the search for a free block to a free list of guaranteed size
** adequate to fulfill the request, combined with efficient free list
** queries using bitmasks and architecture-specific bit-manipulation
** routines.
**
** Most modern processors provide instructions to count leading zeroes
** in a word, find the lowest and highest set bit, etc. These
** specific implementations will be used when available, falling back
** to a reasonably efficient generic implementation.
**
** NOTE: TLSF spec relies on ffs/fls returning value 0..31.
** ffs/fls return 1-32 by default, returning 0 for error.
*/

/*
** Detect whether or not we are building for a 32- or 64-bit (LP/LLP)
** architecture. There is no reliable portable method at compile-time.
*/
#if defined (__alpha__) || defined (__ia64__) || defined (__x86_64__) \
    || defined (_WIN64) || defined (__LP64__) || defined (__LLP64__)
    #define TLSF_64BIT
#endif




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
   
/*
** Returns one plus the index of the most significant 1-bit of n,
** or if n is zero, returns zero.
*/
#ifdef TLSF_64BIT
    #define TLSF_FLS(n) ((n) & 0xffffffff00000000ull ? 32 + TLSF_FLS32((size_t)(n) >> 32) : TLSF_FLS32(n))
#else
    #define TLSF_FLS(n) TLSF_FLS32(n)
#endif

#define TLSF_FLS32(n) ((n) & 0xffff0000 ? 16 + TLSF_FLS16((n) >> 16) : TLSF_FLS16(n))
#define TLSF_FLS16(n) ((n) & 0xff00     ?  8 + TLSF_FLS8 ((n) >>  8) : TLSF_FLS8 (n))
#define TLSF_FLS8(n)  ((n) & 0xf0       ?  4 + TLSF_FLS4 ((n) >>  4) : TLSF_FLS4 (n))
#define TLSF_FLS4(n)  ((n) & 0xc        ?  2 + TLSF_FLS2 ((n) >>  2) : TLSF_FLS2 (n))
#define TLSF_FLS2(n)  ((n) & 0x2        ?  1 + TLSF_FLS1 ((n) >>  1) : TLSF_FLS1 (n))
#define TLSF_FLS1(n)  ((n) & 0x1        ?  1 : 0)

/*
** Returns round up value of log2(n).
** Note: it is used at compile time.
*/
#define TLSF_LOG2_CEIL(n) ((n) & (n - 1) ? TLSF_FLS(n) : TLSF_FLS(n) - 1)

/*
** gcc 3.4 and above have builtin support, specialized for architecture.
** Some compilers masquerade as gcc; patchlevel test filters them out.
*/
#if defined (__GNUC__) && (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 4)) \
    && defined (__GNUC_PATCHLEVEL__)

#if defined (__SNC__)
/* SNC for Playstation 3. */

tlsf_decl int tlsf_ffs(unsigned int word)
{
    const unsigned int reverse = word & (~word + 1);
    const int bit = 32 - __builtin_clz(reverse);
    return bit - 1;
}

#else
// __builtin_ffs 返回word 从小到大的第一个为1的数值  比如word = 0x02 那么返回2
tlsf_decl int tlsf_ffs(unsigned int word)
{
    return __builtin_ffs(word) - 1;
}

#endif

// __builtin_clz 用于计算无符号整数的最高位前面的0的个数。比如__builtin_clz(0x08) 返回28 

// tlsf_fls(0x08) = 3  也即是 1 << tlsf_fls(x) && x = 最高有效位
tlsf_decl int tlsf_fls(unsigned int word)
{
    // 如果word不为0  那么 返回最高位的1的位置  0x80 则返回4
    const int bit = word ? 32 - __builtin_clz(word) : 0;
    return bit - 1;
}

#elif defined (_MSC_VER) && (_MSC_VER >= 1400) && (defined (_M_IX86) || defined (_M_X64))
/* Microsoft Visual C++ support on x86/X64 architectures. */

#include <intrin.h>

#pragma intrinsic(_BitScanReverse)
#pragma intrinsic(_BitScanForward)

tlsf_decl int tlsf_fls(unsigned int word)
{
    unsigned long index;
    return _BitScanReverse(&index, word) ? index : -1;
}

tlsf_decl int tlsf_ffs(unsigned int word)
{
    unsigned long index;
    return _BitScanForward(&index, word) ? index : -1;
}

#elif defined (_MSC_VER) && defined (_M_PPC)
/* Microsoft Visual C++ support on PowerPC architectures. */

#include <ppcintrinsics.h>

tlsf_decl int tlsf_fls(unsigned int word)
{
    const int bit = 32 - _CountLeadingZeros(word);
    return bit - 1;
}

tlsf_decl int tlsf_ffs(unsigned int word)
{
    const unsigned int reverse = word & (~word + 1);
    const int bit = 32 - _CountLeadingZeros(reverse);
    return bit - 1;
}

#elif defined (__ARMCC_VERSION)
/* RealView Compilation Tools for ARM */

tlsf_decl int tlsf_ffs(unsigned int word)
{
    const unsigned int reverse = word & (~word + 1);
    const int bit = 32 - __clz(reverse);
    return bit - 1;
}

tlsf_decl int tlsf_fls(unsigned int word)
{
    const int bit = word ? 32 - __clz(word) : 0;
    return bit - 1;
}

#elif defined (__ghs__)
/* Green Hills support for PowerPC */

#include <ppc_ghs.h>

tlsf_decl int tlsf_ffs(unsigned int word)
{
    const unsigned int reverse = word & (~word + 1);
    const int bit = 32 - __CLZ32(reverse);
    return bit - 1;
}

tlsf_decl int tlsf_fls(unsigned int word)
{
    const int bit = word ? 32 - __CLZ32(word) : 0;
    return bit - 1;
}

#else
/* Fall back to generic implementation. */

/* Implement ffs in terms of fls. */
tlsf_decl int tlsf_ffs(unsigned int word)
{
    const unsigned int reverse = word & (~word + 1);
    return TLSF_FLS32(reverse) - 1;
}

tlsf_decl int tlsf_fls(unsigned int word)
{
    return TLSF_FLS32(word) - 1;
}

#endif

/* Possibly 64-bit version of tlsf_fls. */
#if defined (TLSF_64BIT)
tlsf_decl int tlsf_fls_sizet(size_t size)
{
    int high = (int)(size >> 32);
    int bits = 0;
    if(high) {
        bits = 32 + tlsf_fls(high);
    }
    else {
        bits = tlsf_fls((int)size & 0xffffffff);

    }
    return bits;
}
#else
#define tlsf_fls_sizet tlsf_fls
#endif

#undef tlsf_decl

/*
** Constants.
*/

/* Public constants: may be modified. */
enum tlsf_public {
    /* log2 of number of linear subdivisions of block sizes. Larger
    ** values require more memory in the control structure. Values of
    ** 4 or 5 are typical.
    */
    SL_INDEX_COUNT_LOG2 = 5,
};

/* Private constants: do not modify. */
enum tlsf_private {
#if defined (TLSF_64BIT)
    /* All allocation sizes and addresses are aligned to 8 bytes. */
    ALIGN_SIZE_LOG2 = 3,
#else
    /* All allocation sizes and addresses are aligned to 4 bytes. */
    ALIGN_SIZE_LOG2 = 2,
#endif
    ALIGN_SIZE = (1 << ALIGN_SIZE_LOG2),

    /*
    ** We support allocations of sizes up to (1 << FL_INDEX_MAX) bits.
    ** However, because we linearly subdivide the second-level lists, and
    ** our minimum size granularity is 4 bytes, it doesn't make sense to
    ** create first-level lists for sizes smaller than SL_INDEX_COUNT * 4,
    ** or (1 << (SL_INDEX_COUNT_LOG2 + 2)) bytes, as there we will be
    ** trying to split size ranges into more slots than we have available.
    ** Instead, we calculate the minimum threshold size, and place all
    ** blocks below that size into the 0th first-level list.
    */

#if defined (TLSF_MAX_POOL_SIZE)
    //FL_INDEX_MAX = 15
    FL_INDEX_MAX = TLSF_LOG2_CEIL(TLSF_MAX_POOL_SIZE),
#elif defined (TLSF_64BIT)
    /*
    ** TODO: We can increase this to support larger sizes, at the expense
    ** of more overhead in the TLSF structure.
    */
    FL_INDEX_MAX = 32,
#else
    FL_INDEX_MAX = 30,
#endif
    // SL_INDEX_COUNT   32
    // FL_INDEX_SHIFT   7
    // FL_INDEX_COUNT   9
    // SMALL_BLOCK_SIZE 128
    SL_INDEX_COUNT = (1 << SL_INDEX_COUNT_LOG2),
    FL_INDEX_SHIFT = (SL_INDEX_COUNT_LOG2 + ALIGN_SIZE_LOG2),
    FL_INDEX_COUNT = (FL_INDEX_MAX - FL_INDEX_SHIFT + 1),
    SMALL_BLOCK_SIZE = (1 << FL_INDEX_SHIFT),
};

/*
** Cast and min/max macros.
*/

#define tlsf_cast(t, exp)   ((t) (exp))
#define tlsf_min(a, b)      ((a) < (b) ? (a) : (b))
#define tlsf_max(a, b)      ((a) > (b) ? (a) : (b))

/*
** Set assert macro, if it has not been provided by the user.
*/
#define tlsf_assert LV_ASSERT

#if !defined (tlsf_assert)
    #define tlsf_assert assert
#endif

/*
** Static assertion mechanism.
*/

#define _tlsf_glue2(x, y) x ## y
#define _tlsf_glue(x, y) _tlsf_glue2(x, y)
#define tlsf_static_assert(exp) \
    typedef char _tlsf_glue(static_assert, __LINE__) [(exp) ? 1 : -1]

/* This code has been tested on 32- and 64-bit (LP/LLP) architectures. */
tlsf_static_assert(sizeof(int) * CHAR_BIT == 32);
tlsf_static_assert(sizeof(size_t) * CHAR_BIT >= 32);
tlsf_static_assert(sizeof(size_t) * CHAR_BIT <= 64);

/* SL_INDEX_COUNT must be <= number of bits in sl_bitmap's storage type. */
tlsf_static_assert(sizeof(unsigned int) * CHAR_BIT >= SL_INDEX_COUNT);

/* Ensure we've properly tuned our sizes. */
tlsf_static_assert(ALIGN_SIZE == SMALL_BLOCK_SIZE / SL_INDEX_COUNT);

/*
** Data structures and associated constants.
*/

/*
** Block header structure.
**
** There are several implementation subtleties involved:
** - The prev_phys_block field is only valid if the previous block is free.
** - The prev_phys_block field is actually stored at the end of the
**   previous block. It appears at the beginning of this structure only to
**   simplify the implementation.
** - The next_free / prev_free fields are only valid if the block is free.
*/
typedef struct block_header_t {
    /* Points to the previous physical block. */
    struct block_header_t * prev_phys_block;

    /* The size of this block, excluding the block header. */
    size_t size;

    /* Next and previous free blocks. */
    struct block_header_t * next_free;
    struct block_header_t * prev_free;
} block_header_t;


/*
** Since block sizes are always at least a multiple of 4, the two least
** significant bits of the size field are used to store the block status:
** - bit 0: whether block is busy or free
** - bit 1: whether previous block is busy or free
   bit0为1表示当前block空闲；bit0为0表示当前block已被申请；
   bit1为1表示物理上前一个block空闲；bit1为0表示物理上前一个block已被申请。
*/
static const size_t block_header_free_bit = 1 << 0;
static const size_t block_header_prev_free_bit = 1 << 1;


/*
** The size of the block header exposed to used blocks is the size field.
** The prev_phys_block field is stored *inside* the previous free block.
*/
static const size_t block_header_overhead = sizeof(size_t);

/* User data starts directly after the size field in a used block. */
// 返回8
static const size_t block_start_offset =
    offsetof(block_header_t, size) + sizeof(size_t);

/*
** A free block must be large enough to store its header minus the size of
** the prev_phys_block field, and no larger than the number of addressable
** bits for FL_INDEX.
*/
//一个控制块 最少的数据大小
static const size_t block_size_min =
    sizeof(block_header_t) - sizeof(block_header_t *);

//返回控制块的最大大小
static const size_t block_size_max = tlsf_cast(size_t, 1) << FL_INDEX_MAX;

//TLSF 核心的控制块
/* The TLSF control structure. */
// 这玩意就是来表示和控制 空闲块的  哪个地方为1 就表示那块有空闲块
typedef struct control_t {
    /* Empty lists point at this block to indicate they are free. */
    /* 空节点(作为哨兵节点指示不含空闲内存块的空的空闲链表) */
    block_header_t block_null;

    /* Bitmaps for free lists. */
    //初始化是0 
    //只要以下变量的位为1 表示那个位置有空闲的块
    unsigned int fl_bitmap;
    unsigned int sl_bitmap[FL_INDEX_COUNT]; //sl_bitmap[9] 

    /* Head of free lists. */
    block_header_t * blocks[FL_INDEX_COUNT][SL_INDEX_COUNT]; //[9][32]
} control_t;




/* A type used for casting when doing pointer arithmetic. */
typedef ptrdiff_t tlsfptr_t;

/*
** block_header_t member functions.
*/

//size 最低的两个位 用来标记的 这里是清空最后的两个位置 0表示使用
static size_t block_size(const block_header_t * block)
{
    return block->size & ~(block_header_free_bit | block_header_prev_free_bit);
}

//设置 blocK的大小 保持 后两个标志位
static void block_set_size(block_header_t * block, size_t size)
{
    const size_t oldsize = block->size;
    block->size = size | (oldsize & (block_header_free_bit | block_header_prev_free_bit));
}

//设置块为最后一块
static int block_is_last(const block_header_t * block)
{
    return block_size(block) == 0;
}


//判断块是否为空闲 返回1则是空闲
static int block_is_free(const block_header_t * block)
{
    return tlsf_cast(int, block->size & block_header_free_bit);
}
//设置块为空闲  block的最后一位设置为1
static void block_set_free(block_header_t * block)
{
    block->size |= block_header_free_bit;
}
//设置块为使用  block的最后一位设置为0
static void block_set_used(block_header_t * block)
{
    block->size &= ~block_header_free_bit;
}


//判断前面块是否为空闲 返回1则是空闲 0则被使用
static int block_is_prev_free(const block_header_t * block)
{
    return tlsf_cast(int, block->size & block_header_prev_free_bit);
}
//设置前面块为空闲  block的倒数2位设置为1
static void block_set_prev_free(block_header_t * block)
{
    block->size |= block_header_prev_free_bit;
}
//设置前面块为使用  block的倒数2位设置为0
static void block_set_prev_used(block_header_t * block)
{
    block->size &= ~block_header_prev_free_bit;
}


//在block 被使用的时候 返回的指针就是 next_free 的地址  这里吧指针往前挪8个字节  就是prev_phys_block的地址
static block_header_t * block_from_ptr(const void * ptr)
{
    return tlsf_cast(block_header_t *,
                     tlsf_cast(unsigned char *, ptr) - block_start_offset);
}

//同理 block 加上8个字节 就是申请内存的地址
static void * block_to_ptr(const block_header_t * block)
{
    return tlsf_cast(void *,
                     tlsf_cast(unsigned char *, block) + block_start_offset);
}


/* Return location of next block after block of given size. */
// 大概就是在的内存池子中 分割出很多快内存的核心了  把地址位移size后 强制转换为控制块
static block_header_t * offset_to_block(const void * ptr, size_t size)
{
    return tlsf_cast(block_header_t *, tlsf_cast(tlsfptr_t, ptr) + size);
}


/* Return location of previous block. */
//返回块的前一个块地址 前一块物理控制块必须是空闲的
static block_header_t * block_prev(const block_header_t * block)
{
    tlsf_assert(block_is_prev_free(block) && "previous block must be free");
    return block->prev_phys_block;
}

/* Return location of next existing block. */
//返回下一个内存块下一个控制块地址  该是block
static block_header_t * block_next(const block_header_t * block)
{
    block_header_t * next = offset_to_block(block_to_ptr(block),
                                            block_size(block) - block_header_overhead);
    tlsf_assert(!block_is_last(block));
    return next;
}

/* Link a new block with its physical neighbor, return the neighbor. */
// 把该块和下一个物理块链接起来  下一个物理块地址  就是该块加上块的大小
static block_header_t * block_link_next(block_header_t * block)
{
    block_header_t * next = block_next(block);
    next->prev_phys_block = block;
    return next;
}

//只是简单的设置标志位 该块为空闲 那么这个块的标志 和 物理上下一个块的prev 标志都清位0 
static void block_mark_as_free(block_header_t * block)
{
    /* Link the block to the next block, first. */
    block_header_t * next = block_link_next(block);
    block_set_prev_free(next);
    block_set_free(block);
}
//同上 只是设置为了使用  标志位为0表示使用
static void block_mark_as_used(block_header_t * block)
{
    block_header_t * next = block_next(block);
    block_set_prev_used(next);
    block_set_used(block);
}


//把x 向偶数的align 取上整 假设align为8
//0~8  ---> 8
//9~16 ---> 16
static size_t align_up(size_t x, size_t align)
{
    tlsf_assert(0 == (align & (align - 1)) && "must align to a power of two");
    return (x + (align - 1)) & ~(align - 1);
}

//把x 向偶数的align 取下整 假设align为8
//0~8  ---> 0
//9~16 ---> 8
static size_t align_down(size_t x, size_t align)
{
    tlsf_assert(0 == (align & (align - 1)) && "must align to a power of two");
    return x - (x & (align - 1));
}

//指针对align 取上整
static void * align_ptr(const void * ptr, size_t align)
{
    const tlsfptr_t aligned =
        (tlsf_cast(tlsfptr_t, ptr) + (align - 1)) & ~(align - 1);
    tlsf_assert(0 == (align & (align - 1)) && "must align to a power of two");
    return tlsf_cast(void *, aligned);
}

/*
** Adjust an allocation size to be aligned to word size, and no smaller
** than internal minimum.
*/

/// @brief 对输入的size进行处理 使其对align向上取整 size小于block_size_min 时 返回block_size_min
/// @param size 
/// @param align 
/// @return  
static size_t adjust_request_size(size_t size, size_t align)
{
    size_t adjust = 0;
    if(size) {
        const size_t aligned = align_up(size, align);

        /* aligned sized must not exceed block_size_max or we'll go out of bounds on sl_bitmap */
        if(aligned < block_size_max) {
            adjust = tlsf_max(aligned, block_size_min);
        }
    }
    return adjust;
}

/*
** TLSF utility functions. In most cases, these are direct translations of
** the documentation found in the white paper.
*/

/// @brief  根据输入的size 返回合适的 fli  sli 位置
/// @param size 
/// @param fli  返回FLI的值 128以下为0  128~256 --> 1   256~512 --> 2   512~1024 --> 3
/// @param sli  fli 区间下 /32 为一个区间  129 --> 0
static void mapping_insert(size_t size, int * fli, int * sli)
{
    int fl, sl;
    // 小于128 的时候 那么就fl = 0  sl  =  size/4
    if(size < SMALL_BLOCK_SIZE) {
        /* Store small blocks in first list. */
        fl = 0;
        sl = tlsf_cast(int, size) / (SMALL_BLOCK_SIZE / SL_INDEX_COUNT);
    }
    else {
        /* 最高位的1所在位置就是向下取整log2(size) */
        fl = tlsf_fls_sizet(size);
        sl = tlsf_cast(int, size >> (fl - SL_INDEX_COUNT_LOG2)) ^ (1 << SL_INDEX_COUNT_LOG2);
        fl -= (FL_INDEX_SHIFT - 1);
    }
    *fli = fl;
    *sli = sl;
}


/*
tlsf在申请内存时，会提级申请，提级操作在mapping_search中实现。
mapping_search在调用mapping_insert计算fli和sli之前，会先对size做一个增加的操作，
具体来说，将size增加其所属二级区间的大小再减1（同属一个一级区间的所有二级区间有着相同的大小），
使其落入未增加之前所属二级区间的下一个区间，也即提升到邻接的更大的二级区间。
有一个特殊情况：size等于其所属二级区间的左边界，此时，即便增加size也无法实现提升。
但这不存在问题，因为此时size所属的二级区间内的任一空闲内存块的大小都是满足要求的（>=size），
换句话说，此时根本无需提升。

需要注意的是，这样一个提级的操作，使得我们在计算最大空闲内存块（largest_free_block）的大小时，
需要将真实的最大内存块的大小向减小的方向，按其所属的二级区间的大小对齐。这是显然的，
不考虑特殊情况的话，size提升之后得到size' > size，如果最大内存块的大小为size，那么也是不够的，
因为提级之后，我们需要的是size'。
*/
/* This version rounds up to the next block size (for allocations) */
static void mapping_search(size_t size, int * fli, int * sli)
{
    //不知道这里加上round 的意义是啥  这样的话 会导致129的 SLI 变为1
    // 所有用TLSF申请块内存的时候 都会往大的那块去申请  原因就是因为后续在释放内存的时候 同一区间不一定有够用的
    // 就比如你释放内存为257 的内存 那么此时在blocks[1][0]的位置上就有会有位置  但是后续在申请大小为258的内存时 如果不往上拿取 blocks[1][1] 就会可能不够
    // 所以往size += round; 就等于 往sli + 1  边界倒是无所谓
    if(size >= SMALL_BLOCK_SIZE) {
        const size_t round = (1 << (tlsf_fls_sizet(size) - SL_INDEX_COUNT_LOG2)) - 1;
        size += round;
    }          
    mapping_insert(size, fli, sli);
}


//搜索合适的block?
static block_header_t * search_suitable_block(control_t * control, int * fli, int * sli)
{
    int fl = *fli;
    int sl = *sli;

    /*
    ** First, search for a block in the list associated with the given
    ** fl/sl index.
    */
   
	/* 从二级位图中将二级索引对应的bit及更高位的bit都取出来 */
    unsigned int sl_map = control->sl_bitmap[fl] & (~0U << sl);
    /* 如果结果为0，就说明当前整个一级区间已经没有大小足够的空闲内存块了 */
    if(!sl_map) {
        /* No block exists. Search in the next largest first-level list. */
        /* 因此要尝试往更大的一级区间查找，也即： */
		/* 取出一级索引对应bit更高位的bit */
        const unsigned int fl_map = control->fl_bitmap & (~0U << (fl + 1));
       /* 如果为0，说明找不到大小足够的空闲内存块了  这里的~0 << (fl + 1) 会返回f1上级的所有有空闲的位置标识*/
        if(!fl_map) {
            /* No free blocks available, memory has been exhausted. */
            return 0;
        }
        /* 否则就从更高位的bit中取出最低的那个不为0的bit */
        fl = tlsf_ffs(fl_map);
        *fli = fl;
        sl_map = control->sl_bitmap[fl];
    }
    tlsf_assert(sl_map && "internal error - second level bitmap is null");
    /* 从新的二级位图中找到最低位的bit所在位置作为新的二级索引 */
	/* 显然，sl_map肯定是非0的，所以新的二级索引肯定能找到 */
    sl = tlsf_ffs(sl_map);
    *sli = sl;

    /* Return the first block in the free list. */
    return control->blocks[fl][sl];
}




/* Remove a free block from the free list.*/
//从空闲列表中移出来  看不懂
static void remove_free_block(control_t * control, block_header_t * block, int fl, int sl)
{
    /* 循环链表移除节点 */
    block_header_t * prev = block->prev_free;
    block_header_t * next = block->next_free;
    tlsf_assert(prev && "prev_free field can not be null");
    tlsf_assert(next && "next_free field can not be null");
    next->prev_free = prev;
    prev->next_free = next;

    /* If this block is the head of the free list, set new head. */
    //如果此块 是空闲列表的头部，请设置新的头部
    if(control->blocks[fl][sl] == block) {
        /* 如果要删除的节点恰好就是头结点，那么需要将头节点调整为要删除节点的下一个节点 */
        control->blocks[fl][sl] = next;

        //大概率是block_null
         /* 如果新的头结点指向了block_null，说明fl及sl对应的区间已经没有空闲块了 */
        /* If the new head is null, clear the bitmap. */
        if(next == &control->block_null) {
             /* 二级区间对应的bitmap肯定是要清除的 */
            control->sl_bitmap[fl] &= ~(1U << sl);

            /* If the second bitmap is now empty, clear the fl bitmap. */
            /* 若fl对应的一级区间包含的所有二级区间全部都空了，那么一级区间对应的bitmap也要清除 */
            if(!control->sl_bitmap[fl]) {
                control->fl_bitmap &= ~(1U << fl);
            }
        }
    }
}





/* Insert a free block into the free block list. */
//插入空闲列表
static void insert_free_block(control_t * control, block_header_t * block, int fl, int sl)
{
    block_header_t * current = control->blocks[fl][sl];
    tlsf_assert(current && "free list cannot have a null entry");
    tlsf_assert(block && "cannot insert a null entry into the free list");
    block->next_free = current;
    block->prev_free = &control->block_null;
    current->prev_free = block;

    tlsf_assert(block_to_ptr(block) == align_ptr(block_to_ptr(block), ALIGN_SIZE)
                && "block not aligned properly");
    /*
    ** Insert the new block at the head of the list, and mark the first-
    ** and second-level bitmaps appropriately.
    */
   ///* 设置fl及sl对应的bitmap，表示相应的区间存在空闲的内存块
   //（至少存在一个空闲块==>刚刚插入的那个） */
   // 也即是位数为1的情况下表示有空闲的块
    control->blocks[fl][sl] = block;
    control->fl_bitmap |= (1U << fl);
    control->sl_bitmap[fl] |= (1U << sl);
}



/* Remove a given block from the free list. */
//用于从空闲链表中移除一个给定的block
static void block_remove(control_t * control, block_header_t * block)
{
    int fl, sl;
    mapping_insert(block_size(block), &fl, &sl);
    remove_free_block(control, block, fl, sl);
}



/* Insert a given block into the free list. */
//把块插入空闲列表
static void block_insert(control_t * control, block_header_t * block)
{
    int fl, sl;
    mapping_insert(block_size(block), &fl, &sl);
    insert_free_block(control, block, fl, sl);
}




//如果块的大小大于24 那么就可以分割？
static int block_can_split(block_header_t * block, size_t size)
{
    return block_size(block) >= sizeof(block_header_t) + size;
}



/* Split a block into two, the second of which is free. */
static block_header_t * block_split(block_header_t * block, size_t size)
{
    /* Calculate the amount of space left in the remaining block. */
    /* 把当前block的ptr指针向下挪size个字节，再向上挪sizeof(size_t) */
    /* 更准确的应当理解为向上挪sizeof(block_header_t *) */
    /* 得到的指针就指向分割后剩下的block，当然此时还未给其填充元数据，仅仅是找到了位置 */
    block_header_t * remaining =
        offset_to_block(block_to_ptr(block), size - block_header_overhead);

    /* 剩下的block的大小是原block大小减去分割的size以及一个block的元数据开销(分割完block的数量会加一) */
    const size_t remain_size = block_size(block) - (size + block_header_overhead);

    tlsf_assert(block_to_ptr(remaining) == align_ptr(block_to_ptr(remaining), ALIGN_SIZE)
                && "remaining block not aligned properly");

    tlsf_assert(block_size(block) == remain_size + size + block_header_overhead);
    /* 设置剩下的block的元数据 */
    block_set_size(remaining, remain_size);
    tlsf_assert(block_size(remaining) >= block_size_min && "block split with invalid size");
    /* 设置分割出的block的元数据 */
    block_set_size(block, size);
	/* 剩下的block是刚分割得到的，热乎着呢，肯定没被申请 */
	/* 因此标记为空闲，并穿串儿 */
    block_mark_as_free(remaining);

    return remaining;
}

/* Absorb a free block's storage into an adjacent previous free block. */
//合并操作
static block_header_t * block_absorb(block_header_t * prev, block_header_t * block)
{
    tlsf_assert(!block_is_last(prev) && "previous block can't be last");
    /* Note: Leaves flags untouched. */
    prev->size += block_size(block) + block_header_overhead;

    block_link_next(prev);
    return prev;
}

/* Merge a just-freed block with an adjacent previous free block. */
//内存块的合并 合并前一个物理块
static block_header_t * block_merge_prev(control_t * control, block_header_t * block)
{
    /* 合并前一个block的前提是前一个block要空闲 */
    if(block_is_prev_free(block)) {
        /* 若判断前一个block空闲的话，其实已经满足了一个隐含的条件：前一个block是存在的 */
        block_header_t * prev = block_prev(block);
        tlsf_assert(prev && "prev physical block can't be null");
        tlsf_assert(block_is_free(prev) && "prev block is not free though marked as such");
        /* 此时前一个block还位于空闲链表，先将其摘出来 */
        block_remove(control, prev);
        /* 合并操作，分别传入物理上前一个和后一个block */
        block = block_absorb(prev, block);
    }
    return block;
}

/* Merge a just-freed block with an adjacent free block. */
static block_header_t * block_merge_next(control_t * control, block_header_t * block)
{
    /* 首先保证后一个block是存在的 */
    block_header_t * next = block_next(block);
    tlsf_assert(next && "next physical block can't be null");
    /* 其次后一个block要空闲 */
    if(block_is_free(next)) {
        /* 且不能是最后一个block */
	    /* 最后一个block必然是非空闲的，堆创建的时候就将哨兵block设置为已使用 */
	    /* 因此若该断言触发的话，基本可以说明堆已经被破坏了 */
        tlsf_assert(!block_is_last(block) && "previous block can't be last");
        block_remove(control, next);
        block = block_absorb(block, next);
    }
    return block;
}


//从空闲块的头部分割出指定大小的内存，并将剩下的内存块归还给堆
/* Trim any trailing block space off the end of a block, return to pool. */
static void block_trim_free(control_t * control, block_header_t * block, size_t size)
{
    /* 既然是要分割空闲块，那么肯定要是空闲块 */
    tlsf_assert(block_is_free(block) && "block must be free");
    /* block本身可用的内存总不能比指定分割的大小还小吧，所以校验一下： */
	/* block_size(block) >= sizeof(block_header_t) + size */
    if(block_can_split(block, size)) {
        /* 分割并返回分割出的block————remaining_block */
        block_header_t * remaining_block = block_split(block, size);
        /* 对于空闲块，必须得穿串儿 */
		/* 尽管它即将不是空闲的了 */
        block_link_next(block);
        /* 被分割的block是空闲的 */
        block_set_prev_free(remaining_block);
        /* 将分割出的block插入空闲链表(归还给堆) */
        block_insert(control, remaining_block);
    }
}



/* Trim any trailing block space off the end of a used block, return to pool. */
static void block_trim_used(control_t * control, block_header_t * block, size_t size)
{
    tlsf_assert(!block_is_free(block) && "block must be used");
    if(block_can_split(block, size)) {
        /* If the next block is free, we must coalesce. */
        block_header_t * remaining_block = block_split(block, size);
        block_set_prev_used(remaining_block);

        remaining_block = block_merge_next(control, remaining_block);
        block_insert(control, remaining_block);
    }
}

static block_header_t * block_trim_free_leading(control_t * control, block_header_t * block, size_t size)
{
    block_header_t * remaining_block = block;
    if(block_can_split(block, size)) {
        /* We want the 2nd block. */
        remaining_block = block_split(block, size - block_header_overhead);
        block_set_prev_free(remaining_block);
        block_link_next(block);
        block_insert(control, block);
    }
    return remaining_block;
}

//申请函数用到的
static block_header_t * block_locate_free(control_t * control, size_t size)
{
    int fl = 0, sl = 0;
    block_header_t * block = 0;

    if(size) {
        //通过size寻找f1 s1
        mapping_search(size, &fl, &sl);

        /*
        ** mapping_search can futz with the size, so for excessively large sizes it can sometimes wind up
        ** with indices that are off the end of the block array.
        ** So, we protect against that here, since this is the only callsite of mapping_search.
        ** Note that we don't need to check sl, since it comes from a modulo operation that guarantees it's always in range.
        */
        //如果 f1 在预设定的大小内  则返回control->blocks[FL_INDEX_COUNT][SL_INDEX_COUNT]的地址
        if(fl < FL_INDEX_COUNT) {
            block = search_suitable_block(control, &fl, &sl);
        }
    }

    if(block) {
        tlsf_assert(block_size(block) >= size);
        /* 将找到的大小足够的内存块从空闲链表摘除 */
        remove_free_block(control, block, fl, sl);
    }
    return block;
}



//分割内存
static void * block_prepare_used(control_t * control, block_header_t * block, size_t size)
{
    void * p = 0;
    if(block) {
        tlsf_assert(size && "size must be non-zero");
        block_trim_free(control, block, size);
        block_mark_as_used(block);
        p = block_to_ptr(block);
    }
    return p;
}

/* Clear structure and point all empty lists at the null block. */
static void control_constructor(control_t * control)
{
    int i, j;
    control->block_null.next_free = &control->block_null;
    control->block_null.prev_free = &control->block_null;
    control->fl_bitmap = 0;
    for(i = 0; i < FL_INDEX_COUNT; ++i) {
        control->sl_bitmap[i] = 0;
        for(j = 0; j < SL_INDEX_COUNT; ++j) {
            control->blocks[i][j] = &control->block_null;
        }
    }
}





/*
** Debugging utilities.
*/
typedef struct integrity_t {
    int prev_status;
    int status;
} integrity_t;

#define tlsf_insist(x) { tlsf_assert(x); if (!(x)) { status--; } }

static void integrity_walker(void * ptr, size_t size, int used, void * user)
{
    block_header_t * block = block_from_ptr(ptr);
    integrity_t * integ = tlsf_cast(integrity_t *, user);
    const int this_prev_status = block_is_prev_free(block) ? 1 : 0;
    const int this_status = block_is_free(block) ? 1 : 0;
    const size_t this_block_size = block_size(block);

    int status = 0;
    LV_UNUSED(used);
    tlsf_insist(integ->prev_status == this_prev_status && "prev status incorrect");
    tlsf_insist(size == this_block_size && "block size incorrect");

    integ->prev_status = this_status;
    integ->status += status;
}

int lv_tlsf_check(lv_tlsf_t tlsf)
{
    int i, j;

    control_t * control = tlsf_cast(control_t *, tlsf);
    int status = 0;

    /* Check that the free lists and bitmaps are accurate. */
    for(i = 0; i < FL_INDEX_COUNT; ++i) {
        for(j = 0; j < SL_INDEX_COUNT; ++j) {
            const int fl_map = control->fl_bitmap & (1U << i);
            const int sl_list = control->sl_bitmap[i];
            const int sl_map = sl_list & (1U << j);
            const block_header_t * block = control->blocks[i][j];

            /* Check that first- and second-level lists agree. */
            if(!fl_map) {
                tlsf_insist(!sl_map && "second-level map must be null");
            }

            if(!sl_map) {
                tlsf_insist(block == &control->block_null && "block list must be null");
                continue;
            }

            /* Check that there is at least one free block. */
            tlsf_insist(sl_list && "no free blocks in second-level map");
            tlsf_insist(block != &control->block_null && "block should not be null");

            while(block != &control->block_null) {
                int fli, sli;
                tlsf_insist(block_is_free(block) && "block should be free");
                tlsf_insist(!block_is_prev_free(block) && "blocks should have coalesced");
                tlsf_insist(!block_is_free(block_next(block)) && "blocks should have coalesced");
                tlsf_insist(block_is_prev_free(block_next(block)) && "block should be free");
                tlsf_insist(block_size(block) >= block_size_min && "block not minimum size");

                mapping_insert(block_size(block), &fli, &sli);
                tlsf_insist(fli == i && sli == j && "block size indexed in wrong list");
                block = block->next_free;
            }
        }
    }

    return status;
}

#undef tlsf_insist

static void default_walker(void * ptr, size_t size, int used, void * user)
{
    LV_UNUSED(user);
    printf("\t%p %s size: %x (%p)\n", ptr, used ? "used" : "free", (unsigned int)size, (void *)block_from_ptr(ptr));
}

void lv_tlsf_walk_pool(lv_pool_t pool, lv_tlsf_walker walker, void * user)
{
    lv_tlsf_walker pool_walker = walker ? walker : default_walker;
    block_header_t * block =
        offset_to_block(pool, -(int)block_header_overhead);

    while(block && !block_is_last(block)) {
        pool_walker(
            block_to_ptr(block),
            block_size(block),
            !block_is_free(block),
            user);
        block = block_next(block);
    }
}

size_t lv_tlsf_block_size(void * ptr)
{
    size_t size = 0;
    if(ptr) {
        const block_header_t * block = block_from_ptr(ptr);
        size = block_size(block);
    }
    return size;
}

int lv_tlsf_check_pool(lv_pool_t pool)
{
    /* Check that the blocks are physically correct. */
    integrity_t integ = { 0, 0 };
    lv_tlsf_walk_pool(pool, integrity_walker, &integ);

    return integ.status;
}

/*
** Size of the TLSF structures in a given memory block passed to
** lv_tlsf_create, equal to the size of a control_t
*/
size_t lv_tlsf_size(void)
{
    return sizeof(control_t);
}

size_t lv_tlsf_align_size(void)
{
    return ALIGN_SIZE;
}

size_t lv_tlsf_block_size_min(void)
{
    return block_size_min;
}

size_t lv_tlsf_block_size_max(void)
{
    return block_size_max;
}

/*
** Overhead of the TLSF structures in a given memory block passed to
** lv_tlsf_add_pool, equal to the overhead of a free block and the
** sentinel block.
*/
size_t lv_tlsf_pool_overhead(void)
{
    return 2 * block_header_overhead;
}

size_t lv_tlsf_alloc_overhead(void)
{
    return block_header_overhead;
}



lv_pool_t lv_tlsf_add_pool(lv_tlsf_t tlsf, void * mem, size_t bytes)
{
    block_header_t * block;
    block_header_t * next;

    /* 一个pool的开销是两个size_t */
    /* 堆刚刚建立的时候，开头一个block，尾部还有一个哨兵block */
    const size_t pool_overhead = lv_tlsf_pool_overhead();
    const size_t pool_bytes = align_down(bytes - pool_overhead, ALIGN_SIZE);

    if(((ptrdiff_t)mem % ALIGN_SIZE) != 0) {
        printf("lv_tlsf_add_pool: Memory must be aligned by %u bytes.\n",
               (unsigned int)ALIGN_SIZE);
        return 0;
    }

    if(pool_bytes < block_size_min || pool_bytes > block_size_max) {
#if defined (TLSF_64BIT)
        printf("lv_tlsf_add_pool: Memory size must be between 0x%x and 0x%x00 bytes.\n",
               (unsigned int)(pool_overhead + block_size_min),
               (unsigned int)((pool_overhead + block_size_max) / 256));
#else
        printf("lv_tlsf_add_pool: Memory size must be between %u and %u bytes.\n",
               (unsigned int)(pool_overhead + block_size_min),
               (unsigned int)(pool_overhead + block_size_max));
#endif
        return 0;
    }

    /*
    ** Create the main free block. Offset the start of the block slightly
    ** so that the prev_phys_block field falls outside of the pool -
    ** it will never be used.
    */
    block = offset_to_block(mem, -(tlsfptr_t)block_header_overhead);
    block_set_size(block, pool_bytes);
    block_set_free(block);
    block_set_prev_used(block);
    block_insert(tlsf_cast(control_t *, tlsf), block);

    /* Split the block to create a zero-size sentinel block. */
    next = block_link_next(block);
    block_set_size(next, 0);
    block_set_used(next);
    block_set_prev_free(next);
    return mem;
}

// tlsf堆的销毁  用的比较少
void lv_tlsf_remove_pool(lv_tlsf_t tlsf, lv_pool_t pool)
{
    control_t * control = tlsf_cast(control_t *, tlsf);
    block_header_t * block = offset_to_block(pool, -(int)block_header_overhead);

    int fl = 0, sl = 0;

    tlsf_assert(block_is_free(block) && "block should be free");
    tlsf_assert(!block_is_free(block_next(block)) && "next block should not be free");
    tlsf_assert(block_size(block_next(block)) == 0 && "next block size should be zero");

    mapping_insert(block_size(block), &fl, &sl);
    remove_free_block(control, block, fl, sl);
}

/*
** TLSF main interface.
*/

#if _DEBUG
int test_ffs_fls()
{
    /* Verify ffs/fls work properly. */
    int rv = 0;
    rv += (tlsf_ffs(0) == -1) ? 0 : 0x1;
    rv += (tlsf_fls(0) == -1) ? 0 : 0x2;
    rv += (tlsf_ffs(1) == 0) ? 0 : 0x4;
    rv += (tlsf_fls(1) == 0) ? 0 : 0x8;
    rv += (tlsf_ffs(0x80000000) == 31) ? 0 : 0x10;
    rv += (tlsf_ffs(0x80008000) == 15) ? 0 : 0x20;
    rv += (tlsf_fls(0x80000008) == 31) ? 0 : 0x40;
    rv += (tlsf_fls(0x7FFFFFFF) == 30) ? 0 : 0x80;

#if defined (TLSF_64BIT)
    rv += (tlsf_fls_sizet(0x80000000) == 31) ? 0 : 0x100;
    rv += (tlsf_fls_sizet(0x100000000) == 32) ? 0 : 0x200;
    rv += (tlsf_fls_sizet(0xffffffffffffffff) == 63) ? 0 : 0x400;
#endif

    if(rv) {
        printf("test_ffs_fls: %x ffs/fls tests failed.\n", rv);
    }
    return rv;
}
#endif




lv_tlsf_t lv_tlsf_create(void * mem)
{
    //测试内置的FFS从小到大的第一个为1的数值  比如word = 0x02 那么返回2 
#if _DEBUG
    if(test_ffs_fls()) {
        return 0;
    }
#endif
    //地址不对齐
    if(((tlsfptr_t)mem % ALIGN_SIZE) != 0) {
        printf("lv_tlsf_create: Memory must be aligned to %u bytes.\n",
               (unsigned int)ALIGN_SIZE);
        return 0;
    }

    //地址是4的倍数 初始化control_t部分
    control_constructor(tlsf_cast(control_t *, mem));
    return tlsf_cast(lv_tlsf_t, mem);
}






lv_tlsf_t lv_tlsf_create_with_pool(void * mem, size_t bytes)
{
     /* 在mem的开头初始化control_t */
    lv_tlsf_t tlsf = lv_tlsf_create(mem);
    /* 从mem + sizeof(control_t)的地址开始，直到mem的结束，
    这块内存就是堆刚建立时的最初的空闲内存块 */
    /* 需要把这块内存添加到堆，这块内存的大小显然就是bytes - sizeof(control_t) */
    lv_tlsf_add_pool(tlsf, (char *)mem + lv_tlsf_size(), bytes - lv_tlsf_size());
    return tlsf;
}





void lv_tlsf_destroy(lv_tlsf_t tlsf)
{
    /* Nothing to do. */
    LV_UNUSED(tlsf);
}

lv_pool_t lv_tlsf_get_pool(lv_tlsf_t tlsf)
{
    return tlsf_cast(lv_pool_t, (char *)tlsf + lv_tlsf_size());
}

//申请内存的函数
void * lv_tlsf_malloc(lv_tlsf_t tlsf, size_t size)
{
    control_t * control = tlsf_cast(control_t *, tlsf);
    /* 向上4字节对齐 */
    const size_t adjust = adjust_request_size(size, ALIGN_SIZE);

    /* 查找最合适的空闲内存块 */
    block_header_t * block = block_locate_free(control, adjust);

    /* 尝试分割内存块并向调用者返回ptr指针 */
    return block_prepare_used(control, block, adjust);
}




void * lv_tlsf_memalign(lv_tlsf_t tlsf, size_t align, size_t size)
{
    control_t * control = tlsf_cast(control_t *, tlsf);
    const size_t adjust = adjust_request_size(size, ALIGN_SIZE);

    /*
    ** We must allocate an additional minimum block size bytes so that if
    ** our free block will leave an alignment gap which is smaller, we can
    ** trim a leading free block and release it back to the pool. We must
    ** do this because the previous physical block is in use, therefore
    ** the prev_phys_block field is not valid, and we can't simply adjust
    ** the size of that block.
    */
    const size_t gap_minimum = sizeof(block_header_t);
    const size_t size_with_gap = adjust_request_size(adjust + align + gap_minimum, align);

    /*
    ** If alignment is less than or equals base alignment, we're done.
    ** If we requested 0 bytes, return null, as lv_tlsf_malloc(0) does.
    */
    const size_t aligned_size = (adjust && align > ALIGN_SIZE) ? size_with_gap : adjust;

    block_header_t * block = block_locate_free(control, aligned_size);

    /* This can't be a static assert. */
    tlsf_assert(sizeof(block_header_t) == block_size_min + block_header_overhead);

    if(block) {
        void * ptr = block_to_ptr(block);
        void * aligned = align_ptr(ptr, align);
        size_t gap = tlsf_cast(size_t,
                               tlsf_cast(tlsfptr_t, aligned) - tlsf_cast(tlsfptr_t, ptr));

        /* If gap size is too small, offset to next aligned boundary. */
        if(gap && gap < gap_minimum) {
            const size_t gap_remain = gap_minimum - gap;
            const size_t offset = tlsf_max(gap_remain, align);
            const void * next_aligned = tlsf_cast(void *,
                                                  tlsf_cast(tlsfptr_t, aligned) + offset);

            aligned = align_ptr(next_aligned, align);
            gap = tlsf_cast(size_t,
                            tlsf_cast(tlsfptr_t, aligned) - tlsf_cast(tlsfptr_t, ptr));
        }

        if(gap) {
            tlsf_assert(gap >= gap_minimum && "gap size too small");
            block = block_trim_free_leading(control, block, gap);
        }
    }

    return block_prepare_used(control, block, adjust);
}



void lv_tlsf_free(lv_tlsf_t tlsf, const void * ptr)
{
    /* Don't attempt to free a NULL pointer. */
    if(ptr) {
        control_t * control = tlsf_cast(control_t *, tlsf);
        block_header_t * block = block_from_ptr(ptr);
        /* 要释放的内存肯定得是used */
        tlsf_assert(!block_is_free(block) && "block already marked as free");

        block_mark_as_free(block);
        block = block_merge_prev(control, block);
        block = block_merge_next(control, block);
        /* 将释放的内存块归还给堆 */
        block_insert(control, block);
    }
}

/*
** The TLSF block information provides us with enough information to
** provide a reasonably intelligent implementation of realloc, growing or
** shrinking the currently allocated block as required.
**
** This routine handles the somewhat esoteric edge cases of realloc:
** - a non-zero size with a null pointer will behave like malloc
** - a zero size with a non-null pointer will behave like free
** - a request that cannot be satisfied will leave the original buffer
**   untouched
** - an extended buffer size will leave the newly-allocated area with
**   contents undefined
*/
void * lv_tlsf_realloc(lv_tlsf_t tlsf, void * ptr, size_t size)
{
    control_t * control = tlsf_cast(control_t *, tlsf);
    void * p = 0;

    /* Zero-size requests are treated as free. */
    if(ptr && size == 0) {
        lv_tlsf_free(tlsf, ptr);
    }
    /* Requests with NULL pointers are treated as malloc. */
    else if(!ptr) {
        p = lv_tlsf_malloc(tlsf, size);
    }
    else {
        block_header_t * block = block_from_ptr(ptr);
        block_header_t * next = block_next(block);

        const size_t cursize = block_size(block);
        const size_t combined = cursize + block_size(next) + block_header_overhead;
        const size_t adjust = adjust_request_size(size, ALIGN_SIZE);

        tlsf_assert(!block_is_free(block) && "block already marked as free");

        /*
        ** If the next block is used, or when combined with the current
        ** block, does not offer enough space, we must reallocate and copy.
        */
        if(adjust > cursize && (!block_is_free(next) || adjust > combined)) {
            p = lv_tlsf_malloc(tlsf, size);
            if(p) {
                const size_t minsize = tlsf_min(cursize, size);
                lv_memcpy(p, ptr, minsize);
                lv_tlsf_free(tlsf, ptr);
            }
        }
        else {
            /* Do we need to expand to the next block? */
            if(adjust > cursize) {
                block_merge_next(control, block);
                block_mark_as_used(block);
            }

            /* Trim the resulting block and return the original pointer. */
            block_trim_used(control, block, adjust);
            p = ptr;
        }
    }

    return p;
}

#endif /* LV_MEM_CUSTOM == 0 */
