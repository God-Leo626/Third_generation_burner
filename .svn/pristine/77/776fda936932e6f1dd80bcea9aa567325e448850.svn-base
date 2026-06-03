/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-12-05 18:02:23
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-18 15:31:24
 * @FilePath: \1.third_generation_burner\USER\MODULE\STORE_DATA\store_start_nums.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "store_head.h"

typedef union _HEAD_TAIL_SIGN_
{
   uint32_t u32_value;
   uint8_t u8_buf[4];
}HEAD_TAIL_SIGN;


typedef struct _STORE_DATA_EQUI_ALGO_
{
    uint8_t  head_sign;
    uint8_t  use_sign;      //
    uint16_t data;
}STORE_DATA_EQUI_ALGO;


#define USE_SIGN_ALREADY_USE   (0)
#define USE_SIGN_NEVER_USE     (1)

//数据的标志头
#define STORAGE_DATA_HEAD_SIGN  0x55
//可用的空间
#define AVAILABLE_SPACE         4096


//存储区域的和尾部标记 小端的话 为F7 89 E7 35   //35E8 01F7
#define	STORAGE_AREA_HEAD			0X35e789f7 + STORE_START_ADDRESS   
#define	STORAGE_AREA_TAIL			0Xcb8a59fc + STORE_START_ADDRESS
#define STORAGE_AREA_SIGN_SIZE      (4)


//存储的位置 在30K的地方
#define STORE_START_ADDRESS     0x7800 
#define STORE_END_ADDRESS       STORE_START_ADDRESS +  AVAILABLE_SPACE - 4
#define STORE_DATA_SIZE         (sizeof(STORE_DATA_EQUI_ALGO)) 

//数据存储的头部
#define STORE_DATA_START_ADDRESS  STORE_START_ADDRESS + STORAGE_AREA_SIGN_SIZE
//数据接收最后的位置
#define STORE_DATA_END_ADDRESS    STORE_END_ADDRESS -  STORE_DATA_SIZE



//这个共用体是用来表示区域标识头和尾的
static HEAD_TAIL_SIGN storage_head_sign = {.u32_value = STORAGE_AREA_HEAD};
static HEAD_TAIL_SIGN storage_tail_sign = {.u32_value = STORAGE_AREA_TAIL};


volatile static STORE_DATA_EQUI_ALGO s_equi_data;
volatile static uint16_t will_store_addr = STORE_DATA_START_ADDRESS;
volatile static uint8_t page_over_sign = 0; 

//该函数是用来存储数据的
uint8_t static prvStoreData(void)
{
    uint16_t read_add,write_add;
    STORE_DATA_EQUI_ALGO write_buf[2] = {0};

    //表示已经翻页了    
    if(page_over_sign == 1)
    {
        //直接存第一页
       page_over_sign = 0;
       return xEepromAt24cWriteBuf((uint8_t *)&s_equi_data,will_store_addr ,STORE_DATA_SIZE);  
    }
    //表示是第一个
    if(will_store_addr == STORE_DATA_START_ADDRESS)
    {
        write_add = will_store_addr + STORE_DATA_SIZE;
        s_equi_data.head_sign = STORAGE_DATA_HEAD_SIGN;
        s_equi_data.use_sign = USE_SIGN_NEVER_USE;
        s_equi_data.data = 0;
        write_buf[0] = s_equi_data;
    }
    else
    {   //先读取前面的一个
        TRACE_WP("will_store_addr = %02x\r\n",will_store_addr);
        if(xEepromAt24cReadBuf((uint8_t *)write_buf,will_store_addr - STORE_DATA_SIZE,STORE_DATA_SIZE) != 0)
            return RESULT_ERROR;
        if( (write_buf[0].head_sign == STORAGE_DATA_HEAD_SIGN) && 
            (write_buf[0].use_sign == USE_SIGN_NEVER_USE)      &&
            (write_buf[0].data == s_equi_data.data - 1 ))
        {
            write_buf[0].use_sign =  USE_SIGN_ALREADY_USE;
            write_buf[1] = s_equi_data;
            write_add = will_store_addr - STORE_DATA_SIZE;
        }
        else
        {
            TRACE_WP("write_buf[0] ERROR\r\n");
            TRACE_WP("write_buf[0].head_sign = %x\r\n",write_buf[0].head_sign);
            TRACE_WP("write_buf[0].use_sign = %d\r\n",write_buf[0].use_sign);
            TRACE_WP("write_buf[0].data = %d\r\n",write_buf[0].data);       
            return RESULT_ERROR;
        }
    }
    return xEepromAt24cWriteBuf((uint8_t *)write_buf,write_add,2 * STORE_DATA_SIZE);
}


//每次导入工单时候清空
uint16_t vStoreStartNumClear(void)
{   
    will_store_addr = STORE_DATA_START_ADDRESS; 
    page_over_sign = 0;
    prvStoreData();
}


//开始的时候 调用这个初始化信息
uint8_t vStoreStartInitGetNum(void)
{
    uint16_t i = 0;
    STORE_DATA_EQUI_ALGO equi_data =  {0};
    uint8_t * read_head =  NULL;
    uint8_t * read_tail =  NULL; 
    uint8_t read_buf[AVAILABLE_SPACE] = {0}; //空间换时间了 而且这里是吃的是主堆栈 后续会释放的 总体问题应该不大

    //先判断区域的标志头和尾
    if(xEepromAt24cReadBuf(read_buf,STORE_START_ADDRESS,AVAILABLE_SPACE))
    {
        //这里主要是IIC 没配置好之类的错误
        TRACE_WP("xEepromAt24cReadBuf(&read_head,STORE_START_ADDRESS,4) error\r\n");
        return RESULT_ERROR;
    }
    else
    {    
        read_head = &read_buf[0];
        read_tail = &read_buf[AVAILABLE_SPACE - STORAGE_AREA_SIGN_SIZE];
        for(i = 0 ; i < 4 ;i ++)
        {
            if((read_head[i] != storage_head_sign.u8_buf[i]) && (read_tail[i] != storage_tail_sign.u8_buf[i]))
            {
                TRACE_WP("INIT  error\r\n");
                //存储出错 把首位都存进去
                if(xEepromAt24cWriteBuf(storage_head_sign.u8_buf,STORE_START_ADDRESS,STORAGE_AREA_SIGN_SIZE) != 0)
                    return RESULT_ERROR;
                if(xEepromAt24cWriteBuf(storage_tail_sign.u8_buf,STORE_END_ADDRESS,STORAGE_AREA_SIGN_SIZE) != 0)   
                    return RESULT_ERROR;
                //初始化数据后写进去
                vStoreStartNumClear();
                return RESULT_SUCCESS;
            }
        }
        //头部正常 开始循环读取数据
        for (i = STORAGE_AREA_SIGN_SIZE ; i < AVAILABLE_SPACE - STORAGE_AREA_SIGN_SIZE; i+=STORE_DATA_SIZE)
        {
            memcpy(&equi_data,&read_buf[i],STORE_DATA_SIZE);
            TRACE_WP("%02x %d %x\r\n",equi_data.head_sign,equi_data.use_sign,equi_data.data);
            //头部正确
            if (equi_data.head_sign == STORAGE_DATA_HEAD_SIGN)
            {
                //表示找到了
                if(equi_data.use_sign == USE_SIGN_NEVER_USE)
                {
                    s_equi_data.head_sign =  STORAGE_DATA_HEAD_SIGN;
                    s_equi_data.use_sign = equi_data.use_sign;
                    s_equi_data.data =  equi_data.data;
                    will_store_addr = i + STORE_START_ADDRESS;
                    TRACE_WP("will_store_addr = %02x\r\n",will_store_addr);
                    return RESULT_SUCCESS;
                }             
            }
            else
            {
                return RESULT_ERROR; 
            }
        } 
    }

}

//每次调用都会增加一
void vStoreStartNumAdd(void)
{
    s_equi_data.head_sign =  STORAGE_DATA_HEAD_SIGN;
    s_equi_data.use_sign = USE_SIGN_NEVER_USE;
    s_equi_data.data ++;
    will_store_addr += STORE_DATA_SIZE;
    if(will_store_addr >=STORE_DATA_END_ADDRESS)
    {
        will_store_addr = STORE_DATA_START_ADDRESS;
        page_over_sign  = 1;
    }
    prvStoreData();
}

//获取次数
uint16_t vStoreStartNumGetData(void)
{
    return s_equi_data.data;
}


