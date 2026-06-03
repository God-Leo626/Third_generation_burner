/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-19 16:35:52
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2025-02-18 17:52:43
 * @FilePath: \1.third_generation_burner\USER\EEPROM\EEPROM_AT24C.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "EEPROM_AT24C.h"
#include "stm32f4xx_i2c.h"

static volatile uint32_t  I2CTimeout = I2CT_LONG_TIMEOUT;   
static volatile uint32_t  i2csendsign =  0; //当该值不为0的时候 就表示发送出了问题   



void vEepromAt24cInit(void)
{
  vIicInit(I2C_Speed,I2C_OWN_ADDRESS7);
}


/**
2 * @brief 等待 EEPROM 到准备状态
3 * @param 无
4 * @retval 无
5 */
void prvWaitEepromStandbyState(void)      
{
  vu16 SR1_Tmp = 0;
  I2CTimeout = I2CT_LONG_TIMEOUT;
  do
  {
    I2CTimeout --;
    /* 发送起始信号 */
    I2C_GenerateSTART(EEPROM_I2C, ENABLE);
    /* 读 I2C1 SR1 寄存器 */
    SR1_Tmp = I2C_ReadRegister(EEPROM_I2C, I2C_Register_SR1);
    /* 发送 EEPROM 地址 + 写方向 */
    I2C_Send7bitAddress(EEPROM_I2C, I2C_DEVICE_ADDRESS7, I2C_Direction_Transmitter);
  }while(!(I2C_ReadRegister(EEPROM_I2C, I2C_Register_SR1) & 0x0002) && (I2CTimeout != 0));
  
  /* Clear AF flag */
  I2C_ClearFlag(EEPROM_I2C, I2C_FLAG_AF);
  /* STOP condition */    
  I2C_GenerateSTOP(EEPROM_I2C, ENABLE); 
  if(I2CTimeout == 0)
  {
    i2csendsign |= I2C_EVENT_WAIT_EEPROM_STAND_BY_STATE_ERROR; 
  }
}





uint32_t vEepromAt24PageWrite(u8* pBuffer, uint16_t WriteAddr, uint16_t NumByteToWrite)
{
  uint8_t first_addr;
	uint8_t sec_addr;

  first_addr = (uint8_t)( (WriteAddr>>8) &0x00ff);
	sec_addr = (uint8_t)( (WriteAddr) &0x00ff);

  I2CTimeout = I2CT_LONG_TIMEOUT;
  while(I2C_GetFlagStatus(EEPROM_I2C, I2C_FLAG_BUSY))
  {
    if((I2CTimeout--) == 0) 
    return I2C_FLAG_BUSY_ERROR;
  }


  /* Send START condition */
  I2C_GenerateSTART(EEPROM_I2C, ENABLE);  
  



  /* Test on EV5 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_MODE_SELECT))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_MODE_SELECT_ERROR;
  }



  /* Send EEPROM address for write */
  I2C_Send7bitAddress(EEPROM_I2C, I2C_DEVICE_ADDRESS7, I2C_Direction_Transmitter);





  /* Test on EV6 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED_ERROR;
  }



  /* Send the EEPROM's internal address to write to */    
  I2C_SendData(EEPROM_I2C, first_addr);  


  /* Test on EV8 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(! I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_BYTE_TRANSMITTED))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_BYTE_TRANSMITTED_ERROR;
  }


  I2C_SendData(EEPROM_I2C, sec_addr); 

  /* Test on EV8 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(! I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_BYTE_TRANSMITTED))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_BYTE_TRANSMITTED_ERROR;
  }




  /* While there is data to be written */
  while(NumByteToWrite--)  
  {
    /* Send the current byte */
    I2C_SendData(EEPROM_I2C, *pBuffer); 

    /* Point to the next byte to be written */
    pBuffer++; 
  
    /* Test on EV8 and clear it */
    I2CTimeout = I2CT_FLAG_TIMEOUT;
    while (!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_BYTE_TRANSMITTED))
    {
      if((I2CTimeout--) == 0) 
      return I2C_EVENT_MASTER_BYTE_TRANSMITTED_ERROR;
    }
  }

  /* Send STOP condition */
  I2C_GenerateSTOP(EEPROM_I2C, ENABLE);
  return 0;
}



uint32_t xEepromAt24cWriteBuf(u8* pBuffer, uint16_t WriteAddr, uint16_t NumByteToWrite)
{
  uint16_t NumOfPage = 0, NumOfSingle = 0, Addr = 0, count = 0;

  Addr = WriteAddr % I2C_PageSize;
  count = I2C_PageSize - Addr;
  NumOfPage =  NumByteToWrite / I2C_PageSize;
  NumOfSingle = NumByteToWrite % I2C_PageSize;
  i2csendsign = 0; //标志清空
  /* If WriteAddr is I2C_PageSize aligned  */
  if(Addr == 0) 
  {
    /* If NumByteToWrite < I2C_PageSize */
    if(NumOfPage == 0) 
    {
      i2csendsign = vEepromAt24PageWrite(pBuffer, WriteAddr, NumOfSingle);
      prvWaitEepromStandbyState();
    }
    /* If NumByteToWrite > I2C_PageSize */
    else  
    {
      while(NumOfPage--)
      {
        i2csendsign = vEepromAt24PageWrite(pBuffer, WriteAddr, I2C_PageSize); 
        prvWaitEepromStandbyState();
        WriteAddr +=  I2C_PageSize;
        pBuffer += I2C_PageSize;
      }

      if(NumOfSingle!=0)
      {
        i2csendsign = vEepromAt24PageWrite(pBuffer, WriteAddr, NumOfSingle);
        prvWaitEepromStandbyState();
      }
    }
  }
  /* If WriteAddr is not I2C_PageSize aligned  */
  else 
  {
    /* If NumByteToWrite < I2C_PageSize */
    if(NumOfPage== 0) 
    {
      i2csendsign = vEepromAt24PageWrite(pBuffer, WriteAddr, NumOfSingle);
      prvWaitEepromStandbyState();
    }
    /* If NumByteToWrite > I2C_PageSize */
    else
    {
      NumByteToWrite -= count;
      NumOfPage =  NumByteToWrite / I2C_PageSize;
      NumOfSingle = NumByteToWrite % I2C_PageSize;	
      
      if(count != 0)
      {  
        i2csendsign = vEepromAt24PageWrite(pBuffer, WriteAddr, count);
        prvWaitEepromStandbyState();
        WriteAddr += count;
        pBuffer += count;
      } 
      
      while(NumOfPage--)
      {
        i2csendsign = vEepromAt24PageWrite(pBuffer, WriteAddr, I2C_PageSize);
        prvWaitEepromStandbyState();
        WriteAddr +=  I2C_PageSize;
        pBuffer += I2C_PageSize;  
      }
      if(NumOfSingle != 0)
      {
        i2csendsign = vEepromAt24PageWrite(pBuffer, WriteAddr, NumOfSingle); 
        prvWaitEepromStandbyState();
      }
    }
  } 
  return i2csendsign; 
}


uint32_t xEepromAt24cReadBuf(u8* pBuffer, uint16_t ReadAddr, uint16_t NumByteToRead)
{  
  uint8_t first_addr;
	uint8_t sec_addr;

  first_addr = (uint8_t)( (ReadAddr>>8) &0x00ff);
	sec_addr = (uint8_t)( (ReadAddr) &0x00ff);

  //*((u8 *)0x4001080c) |=0x80; 
  I2CTimeout = I2CT_LONG_TIMEOUT;
  while(I2C_GetFlagStatus(EEPROM_I2C, I2C_FLAG_BUSY))
  {
    if((I2CTimeout--) == 0) 
    return I2C_FLAG_BUSY_ERROR;
  }   

  /* Send START condition */
  I2C_GenerateSTART(EEPROM_I2C, ENABLE);
  //*((u8 *)0x4001080c) &=~0x80;
  
  /* Test on EV5 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_MODE_SELECT))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_MODE_SELECT_ERROR;
  }   


  /* Send EEPROM address for write */
  I2C_Send7bitAddress(EEPROM_I2C, I2C_DEVICE_ADDRESS7, I2C_Direction_Transmitter);


  /* Test on EV6 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED_ERROR;
  }

  /* Clear EV6 by setting again the PE bit */
  I2C_Cmd(EEPROM_I2C, ENABLE);

  /* Send the EEPROM's internal address to write to */
  I2C_SendData(EEPROM_I2C, first_addr);  

  /* Test on EV8 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_BYTE_TRANSMITTED))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_BYTE_TRANSMITTED_ERROR;
  }

  /* Send the EEPROM's internal address to write to */
  I2C_SendData(EEPROM_I2C, sec_addr);  

  /* Test on EV8 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_BYTE_TRANSMITTED))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_BYTE_TRANSMITTED_ERROR;
  }


  /* Send STRAT condition a second time */  
  I2C_GenerateSTART(EEPROM_I2C, ENABLE);
  

  /* Test on EV5 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_MODE_SELECT))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_MODE_SELECT_ERROR;
  }


  /* Send EEPROM address for read */
  I2C_Send7bitAddress(EEPROM_I2C, I2C_DEVICE_ADDRESS7, I2C_Direction_Receiver);
  

  /* Test on EV6 and clear it */
  I2CTimeout = I2CT_FLAG_TIMEOUT;
  while(!I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED))
  {
    if((I2CTimeout--) == 0) 
    return I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED_ERROR;
  }

  /* While there is data to be read */
  while(NumByteToRead)  
  {
    if(NumByteToRead == 1)
    {
      /* Disable Acknowledgement */
      I2C_AcknowledgeConfig(EEPROM_I2C, DISABLE);
      
      /* Send STOP Condition */
      I2C_GenerateSTOP(EEPROM_I2C, ENABLE);
    }

    I2CTimeout = I2CT_LONG_TIMEOUT;
		while(I2C_CheckEvent(EEPROM_I2C, I2C_EVENT_MASTER_BYTE_RECEIVED)==0)
    {
      if((I2CTimeout--) == 0) return I2C_EVENT_MASTER_BYTE_RECEIVED_ERROR;
    }
      {
        /* Read a byte from the device */
        *pBuffer = I2C_ReceiveData(EEPROM_I2C);

        /* Point to the next location where the byte read will be saved */
        pBuffer++; 
        
        /* Decrement the read bytes counter */
        NumByteToRead--;
      }			
  }
  /* Enable Acknowledgement to be ready for another reception */
  I2C_AcknowledgeConfig(EEPROM_I2C, ENABLE);
  return 0;
}


