#line 1 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\23_FUNC_Para\\ExternPrototype.h"



#line 1 "..\\52_STM32F4_System\\stm32f4xx.h"










































 



 



 
    






  


 
  


 







 





#line 88 "..\\52_STM32F4_System\\stm32f4xx.h"







            








 










 
#line 124 "..\\52_STM32F4_System\\stm32f4xx.h"
                                             


 



 



 









 
typedef enum IRQn
{
 
  NonMaskableInt_IRQn         = -14,     
  MemoryManagement_IRQn       = -12,     
  BusFault_IRQn               = -11,     
  UsageFault_IRQn             = -10,     
  SVCall_IRQn                 = -5,      
  DebugMonitor_IRQn           = -4,      
  PendSV_IRQn                 = -2,      
  SysTick_IRQn                = -1,      
 
  WWDG_IRQn                   = 0,       
  PVD_IRQn                    = 1,       
  TAMP_STAMP_IRQn             = 2,       
  RTC_WKUP_IRQn               = 3,       
  FLASH_IRQn                  = 4,       
  RCC_IRQn                    = 5,       
  EXTI0_IRQn                  = 6,       
  EXTI1_IRQn                  = 7,       
  EXTI2_IRQn                  = 8,       
  EXTI3_IRQn                  = 9,       
  EXTI4_IRQn                  = 10,      
  DMA1_Stream0_IRQn           = 11,      
  DMA1_Stream1_IRQn           = 12,      
  DMA1_Stream2_IRQn           = 13,      
  DMA1_Stream3_IRQn           = 14,      
  DMA1_Stream4_IRQn           = 15,      
  DMA1_Stream5_IRQn           = 16,      
  DMA1_Stream6_IRQn           = 17,      
  ADC_IRQn                    = 18,      
  CAN1_TX_IRQn                = 19,      
  CAN1_RX0_IRQn               = 20,      
  CAN1_RX1_IRQn               = 21,      
  CAN1_SCE_IRQn               = 22,      
  EXTI9_5_IRQn                = 23,      
  TIM1_BRK_TIM9_IRQn          = 24,      
  TIM1_UP_TIM10_IRQn          = 25,      
  TIM1_TRG_COM_TIM11_IRQn     = 26,      
  TIM1_CC_IRQn                = 27,      
  TIM2_IRQn                   = 28,      
  TIM3_IRQn                   = 29,      
  TIM4_IRQn                   = 30,      
  I2C1_EV_IRQn                = 31,      
  I2C1_ER_IRQn                = 32,      
  I2C2_EV_IRQn                = 33,      
  I2C2_ER_IRQn                = 34,        
  SPI1_IRQn                   = 35,      
  SPI2_IRQn                   = 36,      
  USART1_IRQn                 = 37,      
  USART2_IRQn                 = 38,      
  USART3_IRQn                 = 39,      
  EXTI15_10_IRQn              = 40,      
  RTC_Alarm_IRQn              = 41,      
  OTG_FS_WKUP_IRQn            = 42,          
  TIM8_BRK_TIM12_IRQn         = 43,      
  TIM8_UP_TIM13_IRQn          = 44,      
  TIM8_TRG_COM_TIM14_IRQn     = 45,      
  TIM8_CC_IRQn                = 46,      
  DMA1_Stream7_IRQn           = 47,      
  FSMC_IRQn                   = 48,      
  SDIO_IRQn                   = 49,      
  TIM5_IRQn                   = 50,      
  SPI3_IRQn                   = 51,      
  UART4_IRQn                  = 52,      
  UART5_IRQn                  = 53,      
  TIM6_DAC_IRQn               = 54,      
  TIM7_IRQn                   = 55,      
  DMA2_Stream0_IRQn           = 56,      
  DMA2_Stream1_IRQn           = 57,      
  DMA2_Stream2_IRQn           = 58,      
  DMA2_Stream3_IRQn           = 59,      
  DMA2_Stream4_IRQn           = 60,      
  ETH_IRQn                    = 61,      
  ETH_WKUP_IRQn               = 62,      
  CAN2_TX_IRQn                = 63,      
  CAN2_RX0_IRQn               = 64,      
  CAN2_RX1_IRQn               = 65,      
  CAN2_SCE_IRQn               = 66,      
  OTG_FS_IRQn                 = 67,      
  DMA2_Stream5_IRQn           = 68,      
  DMA2_Stream6_IRQn           = 69,      
  DMA2_Stream7_IRQn           = 70,      
  USART6_IRQn                 = 71,       
  I2C3_EV_IRQn                = 72,      
  I2C3_ER_IRQn                = 73,      
  OTG_HS_EP1_OUT_IRQn         = 74,      
  OTG_HS_EP1_IN_IRQn          = 75,      
  OTG_HS_WKUP_IRQn            = 76,      
  OTG_HS_IRQn                 = 77,      
  DCMI_IRQn                   = 78,      
  CRYP_IRQn                   = 79,      
  HASH_RNG_IRQn               = 80,       
  FPU_IRQn                    = 81       
} IRQn_Type;



 

#line 1 "..\\52_STM32F4_System\\core_cm4.h"
 




















 
























 













 




 






 

 











#line 100 "..\\52_STM32F4_System\\core_cm4.h"

 
#line 113 "..\\52_STM32F4_System\\core_cm4.h"

#line 142 "..\\52_STM32F4_System\\core_cm4.h"

#line 1 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdint.h"
 
 





 










#line 26 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdint.h"







 

     

     
typedef   signed          char int8_t;
typedef   signed short     int int16_t;
typedef   signed           int int32_t;
typedef   signed       __int64 int64_t;

     
typedef unsigned          char uint8_t;
typedef unsigned short     int uint16_t;
typedef unsigned           int uint32_t;
typedef unsigned       __int64 uint64_t;

     

     
     
typedef   signed          char int_least8_t;
typedef   signed short     int int_least16_t;
typedef   signed           int int_least32_t;
typedef   signed       __int64 int_least64_t;

     
typedef unsigned          char uint_least8_t;
typedef unsigned short     int uint_least16_t;
typedef unsigned           int uint_least32_t;
typedef unsigned       __int64 uint_least64_t;

     

     
typedef   signed           int int_fast8_t;
typedef   signed           int int_fast16_t;
typedef   signed           int int_fast32_t;
typedef   signed       __int64 int_fast64_t;

     
typedef unsigned           int uint_fast8_t;
typedef unsigned           int uint_fast16_t;
typedef unsigned           int uint_fast32_t;
typedef unsigned       __int64 uint_fast64_t;

     
typedef   signed           int intptr_t;
typedef unsigned           int uintptr_t;

     
typedef   signed       __int64 intmax_t;
typedef unsigned       __int64 uintmax_t;




     

     





     





     





     

     





     





     





     

     





     





     





     

     


     


     


     

     


     


     


     

     



     



     


     
    
 



#line 197 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdint.h"

     







     










     











#line 261 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdint.h"



 



#line 144 "..\\52_STM32F4_System\\core_cm4.h"
#line 1 "..\\52_STM32F4_System\\core_cmInstr.h"
 




















 





 



 


 









 







 







 






 








 







 







 









 









 
static __inline __asm uint32_t __REV16(uint32_t value)
{
  rev16 r0, r0
  bx lr
}








 
static __inline __asm int32_t __REVSH(int32_t value)
{
  revsh r0, r0
  bx lr
}










 









 









 









 











 











 











 







 










 










 









 






#line 582 "..\\52_STM32F4_System\\core_cmInstr.h"

   

#line 145 "..\\52_STM32F4_System\\core_cm4.h"
#line 1 "..\\52_STM32F4_System\\core_cmFunc.h"
 




















 





 



 


 





 
 






 
static __inline uint32_t __get_CONTROL(void)
{
  register uint32_t __regControl         __asm("control");
  return(__regControl);
}







 
static __inline void __set_CONTROL(uint32_t control)
{
  register uint32_t __regControl         __asm("control");
  __regControl = control;
}







 
static __inline uint32_t __get_IPSR(void)
{
  register uint32_t __regIPSR          __asm("ipsr");
  return(__regIPSR);
}







 
static __inline uint32_t __get_APSR(void)
{
  register uint32_t __regAPSR          __asm("apsr");
  return(__regAPSR);
}







 
static __inline uint32_t __get_xPSR(void)
{
  register uint32_t __regXPSR          __asm("xpsr");
  return(__regXPSR);
}







 
static __inline uint32_t __get_PSP(void)
{
  register uint32_t __regProcessStackPointer  __asm("psp");
  return(__regProcessStackPointer);
}







 
static __inline void __set_PSP(uint32_t topOfProcStack)
{
  register uint32_t __regProcessStackPointer  __asm("psp");
  __regProcessStackPointer = topOfProcStack;
}







 
static __inline uint32_t __get_MSP(void)
{
  register uint32_t __regMainStackPointer     __asm("msp");
  return(__regMainStackPointer);
}







 
static __inline void __set_MSP(uint32_t topOfMainStack)
{
  register uint32_t __regMainStackPointer     __asm("msp");
  __regMainStackPointer = topOfMainStack;
}







 
static __inline uint32_t __get_PRIMASK(void)
{
  register uint32_t __regPriMask         __asm("primask");
  return(__regPriMask);
}







 
static __inline void __set_PRIMASK(uint32_t priMask)
{
  register uint32_t __regPriMask         __asm("primask");
  __regPriMask = (priMask);
}
 







 







 








 
static __inline uint32_t  __get_BASEPRI(void)
{
  register uint32_t __regBasePri         __asm("basepri");
  return(__regBasePri);
}







 
static __inline void __set_BASEPRI(uint32_t basePri)
{
  register uint32_t __regBasePri         __asm("basepri");
  __regBasePri = (basePri & 0xff);
}
 






 
static __inline uint32_t __get_FAULTMASK(void)
{
  register uint32_t __regFaultMask       __asm("faultmask");
  return(__regFaultMask);
}







 
static __inline void __set_FAULTMASK(uint32_t faultMask)
{
  register uint32_t __regFaultMask       __asm("faultmask");
  __regFaultMask = (faultMask & (uint32_t)1);
}











 
static __inline uint32_t __get_FPSCR(void)
{

  register uint32_t __regfpscr         __asm("fpscr");
  return(__regfpscr);



}







 
static __inline void __set_FPSCR(uint32_t fpscr)
{

  register uint32_t __regfpscr         __asm("fpscr");
  __regfpscr = (fpscr);

}




#line 605 "..\\52_STM32F4_System\\core_cmFunc.h"

 


#line 146 "..\\52_STM32F4_System\\core_cm4.h"
#line 1 "..\\52_STM32F4_System\\core_cm4_simd.h"
 




















 











 


 



 


 

 
#line 106 "..\\52_STM32F4_System\\core_cm4_simd.h"








 



#line 693 "..\\52_STM32F4_System\\core_cm4_simd.h"

 




#line 147 "..\\52_STM32F4_System\\core_cm4.h"








 
#line 182 "..\\52_STM32F4_System\\core_cm4.h"

 
#line 191 "..\\52_STM32F4_System\\core_cm4.h"

 





 









 





 


 
typedef union
{
  struct
  {



    uint32_t _reserved0:16;               
    uint32_t GE:4;                        
    uint32_t _reserved1:7;                

    uint32_t Q:1;                         
    uint32_t V:1;                         
    uint32_t C:1;                         
    uint32_t Z:1;                         
    uint32_t N:1;                         
  } b;                                    
  uint32_t w;                             
} APSR_Type;



 
typedef union
{
  struct
  {
    uint32_t ISR:9;                       
    uint32_t _reserved0:23;               
  } b;                                    
  uint32_t w;                             
} IPSR_Type;



 
typedef union
{
  struct
  {
    uint32_t ISR:9;                       



    uint32_t _reserved0:7;                
    uint32_t GE:4;                        
    uint32_t _reserved1:4;                

    uint32_t T:1;                         
    uint32_t IT:2;                        
    uint32_t Q:1;                         
    uint32_t V:1;                         
    uint32_t C:1;                         
    uint32_t Z:1;                         
    uint32_t N:1;                         
  } b;                                    
  uint32_t w;                             
} xPSR_Type;



 
typedef union
{
  struct
  {
    uint32_t nPRIV:1;                     
    uint32_t SPSEL:1;                     
    uint32_t FPCA:1;                      
    uint32_t _reserved0:29;               
  } b;                                    
  uint32_t w;                             
} CONTROL_Type;

 






 


 
typedef struct
{
  volatile uint32_t ISER[8];                  
       uint32_t RESERVED0[24];
  volatile uint32_t ICER[8];                  
       uint32_t RSERVED1[24];
  volatile uint32_t ISPR[8];                  
       uint32_t RESERVED2[24];
  volatile uint32_t ICPR[8];                  
       uint32_t RESERVED3[24];
  volatile uint32_t IABR[8];                  
       uint32_t RESERVED4[56];
  volatile uint8_t  IP[240];                  
       uint32_t RESERVED5[644];
  volatile  uint32_t STIR;                     
}  NVIC_Type;

 



 






 


 
typedef struct
{
  volatile const  uint32_t CPUID;                    
  volatile uint32_t ICSR;                     
  volatile uint32_t VTOR;                     
  volatile uint32_t AIRCR;                    
  volatile uint32_t SCR;                      
  volatile uint32_t CCR;                      
  volatile uint8_t  SHP[12];                  
  volatile uint32_t SHCSR;                    
  volatile uint32_t CFSR;                     
  volatile uint32_t HFSR;                     
  volatile uint32_t DFSR;                     
  volatile uint32_t MMFAR;                    
  volatile uint32_t BFAR;                     
  volatile uint32_t AFSR;                     
  volatile const  uint32_t PFR[2];                   
  volatile const  uint32_t DFR;                      
  volatile const  uint32_t ADR;                      
  volatile const  uint32_t MMFR[4];                  
  volatile const  uint32_t ISAR[5];                  
       uint32_t RESERVED0[5];
  volatile uint32_t CPACR;                    
} SCB_Type;

 















 






























 



 





















 









 


















 










































 









 









 















 






 


 
typedef struct
{
       uint32_t RESERVED0[1];
  volatile const  uint32_t ICTR;                     
  volatile uint32_t ACTLR;                    
} SCnSCB_Type;

 



 















 






 


 
typedef struct
{
  volatile uint32_t CTRL;                     
  volatile uint32_t LOAD;                     
  volatile uint32_t VAL;                      
  volatile const  uint32_t CALIB;                    
} SysTick_Type;

 












 



 



 









 






 


 
typedef struct
{
  volatile  union
  {
    volatile  uint8_t    u8;                   
    volatile  uint16_t   u16;                  
    volatile  uint32_t   u32;                  
  }  PORT [32];                           
       uint32_t RESERVED0[864];
  volatile uint32_t TER;                      
       uint32_t RESERVED1[15];
  volatile uint32_t TPR;                      
       uint32_t RESERVED2[15];
  volatile uint32_t TCR;                      
} ITM_Type;

 



 



























   







 


 
typedef struct
{
  volatile const  uint32_t TYPE;                     
  volatile uint32_t CTRL;                     
  volatile uint32_t RNR;                      
  volatile uint32_t RBAR;                     
  volatile uint32_t RASR;                     
  volatile uint32_t RBAR_A1;                  
  volatile uint32_t RASR_A1;                  
  volatile uint32_t RBAR_A2;                  
  volatile uint32_t RASR_A2;                  
  volatile uint32_t RBAR_A3;                  
  volatile uint32_t RASR_A3;                  
} MPU_Type;

 









 









 



 









 












 








 


 
typedef struct
{
       uint32_t RESERVED0[1];
  volatile uint32_t FPCCR;                    
  volatile uint32_t FPCAR;                    
  volatile uint32_t FPDSCR;                   
  volatile const  uint32_t MVFR0;                    
  volatile const  uint32_t MVFR1;                    
} FPU_Type;

 



























 



 












 
























 












 







 


 
typedef struct
{
  volatile uint32_t DHCSR;                    
  volatile  uint32_t DCRSR;                    
  volatile uint32_t DCRDR;                    
  volatile uint32_t DEMCR;                    
} CoreDebug_Type;

 




































 






 







































 




 

 
#line 986 "..\\52_STM32F4_System\\core_cm4.h"

#line 993 "..\\52_STM32F4_System\\core_cm4.h"











 





 






 



 



 










 
static __inline void NVIC_SetPriorityGrouping(uint32_t PriorityGroup)
{
  uint32_t reg_value;
  uint32_t PriorityGroupTmp = (PriorityGroup & (uint32_t)0x07);                

  reg_value  =  ((SCB_Type *) ((0xE000E000UL) + 0x0D00UL) )->AIRCR;                                                    
  reg_value &= ~((0xFFFFUL << 16) | (7UL << 8));              
  reg_value  =  (reg_value                                 |
                ((uint32_t)0x5FA << 16) |
                (PriorityGroupTmp << 8));                                      
  ((SCB_Type *) ((0xE000E000UL) + 0x0D00UL) )->AIRCR =  reg_value;
}








 
static __inline uint32_t NVIC_GetPriorityGrouping(void)
{
  return ((((SCB_Type *) ((0xE000E000UL) + 0x0D00UL) )->AIRCR & (7UL << 8)) >> 8);    
}








 
static __inline void NVIC_EnableIRQ(IRQn_Type IRQn)
{
 
  ((NVIC_Type *) ((0xE000E000UL) + 0x0100UL) )->ISER[(uint32_t)((int32_t)IRQn) >> 5] = (uint32_t)(1 << ((uint32_t)((int32_t)IRQn) & (uint32_t)0x1F));  
}








 
static __inline void NVIC_DisableIRQ(IRQn_Type IRQn)
{
  ((NVIC_Type *) ((0xE000E000UL) + 0x0100UL) )->ICER[((uint32_t)(IRQn) >> 5)] = (1 << ((uint32_t)(IRQn) & 0x1F));  
}










 
static __inline uint32_t NVIC_GetPendingIRQ(IRQn_Type IRQn)
{
  return((uint32_t) ((((NVIC_Type *) ((0xE000E000UL) + 0x0100UL) )->ISPR[(uint32_t)(IRQn) >> 5] & (1 << ((uint32_t)(IRQn) & 0x1F)))?1:0));  
}








 
static __inline void NVIC_SetPendingIRQ(IRQn_Type IRQn)
{
  ((NVIC_Type *) ((0xE000E000UL) + 0x0100UL) )->ISPR[((uint32_t)(IRQn) >> 5)] = (1 << ((uint32_t)(IRQn) & 0x1F));  
}








 
static __inline void NVIC_ClearPendingIRQ(IRQn_Type IRQn)
{
  ((NVIC_Type *) ((0xE000E000UL) + 0x0100UL) )->ICPR[((uint32_t)(IRQn) >> 5)] = (1 << ((uint32_t)(IRQn) & 0x1F));  
}








 
static __inline uint32_t NVIC_GetActive(IRQn_Type IRQn)
{
  return((uint32_t)((((NVIC_Type *) ((0xE000E000UL) + 0x0100UL) )->IABR[(uint32_t)(IRQn) >> 5] & (1 << ((uint32_t)(IRQn) & 0x1F)))?1:0));  
}












 
static __inline void NVIC_SetPriority(IRQn_Type IRQn, uint32_t priority)
{
  if(IRQn < 0) {
    ((SCB_Type *) ((0xE000E000UL) + 0x0D00UL) )->SHP[((uint32_t)(IRQn) & 0xF)-4] = ((priority << (8 - 4)) & 0xff); }  
  else {
    ((NVIC_Type *) ((0xE000E000UL) + 0x0100UL) )->IP[(uint32_t)(IRQn)] = ((priority << (8 - 4)) & 0xff);    }         
}













 
static __inline uint32_t NVIC_GetPriority(IRQn_Type IRQn)
{

  if(IRQn < 0) {
    return((uint32_t)(((SCB_Type *) ((0xE000E000UL) + 0x0D00UL) )->SHP[((uint32_t)(IRQn) & 0xF)-4] >> (8 - 4)));  }  
  else {
    return((uint32_t)(((NVIC_Type *) ((0xE000E000UL) + 0x0100UL) )->IP[(uint32_t)(IRQn)]           >> (8 - 4)));  }  
}















 
static __inline uint32_t NVIC_EncodePriority (uint32_t PriorityGroup, uint32_t PreemptPriority, uint32_t SubPriority)
{
  uint32_t PriorityGroupTmp = (PriorityGroup & 0x07);           
  uint32_t PreemptPriorityBits;
  uint32_t SubPriorityBits;

  PreemptPriorityBits = ((7 - PriorityGroupTmp) > 4) ? 4 : 7 - PriorityGroupTmp;
  SubPriorityBits     = ((PriorityGroupTmp + 4) < 7) ? 0 : PriorityGroupTmp - 7 + 4;

  return (
           ((PreemptPriority & ((1 << (PreemptPriorityBits)) - 1)) << SubPriorityBits) |
           ((SubPriority     & ((1 << (SubPriorityBits    )) - 1)))
         );
}















 
static __inline void NVIC_DecodePriority (uint32_t Priority, uint32_t PriorityGroup, uint32_t* pPreemptPriority, uint32_t* pSubPriority)
{
  uint32_t PriorityGroupTmp = (PriorityGroup & 0x07);           
  uint32_t PreemptPriorityBits;
  uint32_t SubPriorityBits;

  PreemptPriorityBits = ((7 - PriorityGroupTmp) > 4) ? 4 : 7 - PriorityGroupTmp;
  SubPriorityBits     = ((PriorityGroupTmp + 4) < 7) ? 0 : PriorityGroupTmp - 7 + 4;

  *pPreemptPriority = (Priority >> SubPriorityBits) & ((1 << (PreemptPriorityBits)) - 1);
  *pSubPriority     = (Priority                   ) & ((1 << (SubPriorityBits    )) - 1);
}





 
static __inline void NVIC_SystemReset(void)
{
  __dsb(0xF);                                                     
 
  ((SCB_Type *) ((0xE000E000UL) + 0x0D00UL) )->AIRCR  = ((0x5FA << 16)      |
                 (((SCB_Type *) ((0xE000E000UL) + 0x0D00UL) )->AIRCR & (7UL << 8)) |
                 (1UL << 2));                    
  __dsb(0xF);                                                      
  while(1);                                                     
}

 



 



 











 
static __inline uint32_t SysTick_Config(uint32_t ticks)
{
  if (ticks > (0xFFFFFFUL << 0))  return (1);             

  ((SysTick_Type *) ((0xE000E000UL) + 0x0010UL) )->LOAD  = (ticks & (0xFFFFFFUL << 0)) - 1;       
  NVIC_SetPriority (SysTick_IRQn, (1<<4) - 1);   
  ((SysTick_Type *) ((0xE000E000UL) + 0x0010UL) )->VAL   = 0;                                           
  ((SysTick_Type *) ((0xE000E000UL) + 0x0010UL) )->CTRL  = (1UL << 2) |
                   (1UL << 1)   |
                   (1UL << 0);                     
  return (0);                                                   
}



 



 



 

extern volatile int32_t ITM_RxBuffer;                     











 
static __inline uint32_t ITM_SendChar (uint32_t ch)
{
  if ((((CoreDebug_Type *) (0xE000EDF0UL))->DEMCR & (1UL << 24))  &&       
      (((ITM_Type *) (0xE0000000UL) )->TCR & (1UL << 0))                  &&       
      (((ITM_Type *) (0xE0000000UL) )->TER & (1UL << 0)        )                    )      
  {
    while (((ITM_Type *) (0xE0000000UL) )->PORT[0].u32 == 0);
    ((ITM_Type *) (0xE0000000UL) )->PORT[0].u8 = (uint8_t) ch;
  }
  return (ch);
}










 
static __inline int32_t ITM_ReceiveChar (void) {
  int32_t ch = -1;                            

  if (ITM_RxBuffer != 0x5AA55AA5) {
    ch = ITM_RxBuffer;
    ITM_RxBuffer = 0x5AA55AA5;        
  }

  return (ch);
}









 
static __inline int32_t ITM_CheckChar (void) {

  if (ITM_RxBuffer == 0x5AA55AA5) {
    return (0);                                  
  } else {
    return (1);                                  
  }
}

 





#line 247 "..\\52_STM32F4_System\\stm32f4xx.h"
#line 1 "..\\52_STM32F4_System\\system_stm32f4xx.h"

























 



 



   
  


 









 



 




 

extern uint32_t SystemCoreClock;           




 



 



 



 



 



 
  
extern void SystemInit(void);
extern void SystemCoreClockUpdate(void);


 









 
  


   
 
#line 248 "..\\52_STM32F4_System\\stm32f4xx.h"
#line 249 "..\\52_STM32F4_System\\stm32f4xx.h"



   
 
typedef int32_t  s32;
typedef int16_t s16;
typedef int8_t  s8;


typedef const int32_t sc32;   
typedef const int16_t sc16;   
typedef const int8_t sc8;    

typedef volatile int32_t  vs32;
typedef volatile int16_t  vs16;
typedef volatile int8_t   vs8;

typedef volatile const int32_t vsc32;   
typedef volatile const int16_t vsc16;   
typedef volatile const int8_t vsc8;    

typedef uint32_t  u32;
typedef uint16_t u16;
typedef uint8_t  u8;
typedef unsigned long long u64;

typedef const uint32_t uc32;   
typedef const uint16_t uc16;   
typedef const uint8_t uc8;    

typedef volatile uint32_t  vu32;
typedef volatile uint16_t vu16;
typedef volatile uint8_t  vu8;

typedef volatile const uint32_t vuc32;   
typedef volatile const uint16_t vuc16;   
typedef volatile const uint8_t vuc8;    






#line 304 "..\\52_STM32F4_System\\stm32f4xx.h"



typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus;

typedef enum {DISABLE = 0, ENABLE = !DISABLE} FunctionalState;


typedef enum {ERROR = 0, SUCCESS = !ERROR} ErrorStatus;



 



    



 

typedef struct
{
  volatile uint32_t SR;      
  volatile uint32_t CR1;           
  volatile uint32_t CR2;     
  volatile uint32_t SMPR1;   
  volatile uint32_t SMPR2;   
  volatile uint32_t JOFR1;   
  volatile uint32_t JOFR2;   
  volatile uint32_t JOFR3;   
  volatile uint32_t JOFR4;   
  volatile uint32_t HTR;     
  volatile uint32_t LTR;     
  volatile uint32_t SQR1;    
  volatile uint32_t SQR2;    
  volatile uint32_t SQR3;    
  volatile uint32_t JSQR;    
  volatile uint32_t JDR1;    
  volatile uint32_t JDR2;    
  volatile uint32_t JDR3;    
  volatile uint32_t JDR4;    
  volatile uint32_t DR;      
} ADC_TypeDef;

typedef struct
{
  volatile uint32_t CSR;     
  volatile uint32_t CCR;     
  volatile uint32_t CDR;    
 
} ADC_Common_TypeDef;




 

typedef struct
{
  volatile uint32_t TIR;   
  volatile uint32_t TDTR;  
  volatile uint32_t TDLR;  
  volatile uint32_t TDHR;  
} CAN_TxMailBox_TypeDef;



 
  
typedef struct
{
  volatile uint32_t RIR;   
  volatile uint32_t RDTR;  
  volatile uint32_t RDLR;  
  volatile uint32_t RDHR;  
} CAN_FIFOMailBox_TypeDef;



 
  
typedef struct
{
  volatile uint32_t FR1;  
  volatile uint32_t FR2;  
} CAN_FilterRegister_TypeDef;



 
  
typedef struct
{
  volatile uint32_t              MCR;                  
  volatile uint32_t              MSR;                  
  volatile uint32_t              TSR;                  
  volatile uint32_t              RF0R;                 
  volatile uint32_t              RF1R;                 
  volatile uint32_t              IER;                  
  volatile uint32_t              ESR;                  
  volatile uint32_t              BTR;                  
  uint32_t                   RESERVED0[88];        
  CAN_TxMailBox_TypeDef      sTxMailBox[3];        
  CAN_FIFOMailBox_TypeDef    sFIFOMailBox[2];      
  uint32_t                   RESERVED1[12];        
  volatile uint32_t              FMR;                  
  volatile uint32_t              FM1R;                 
  uint32_t                   RESERVED2;            
  volatile uint32_t              FS1R;                 
  uint32_t                   RESERVED3;            
  volatile uint32_t              FFA1R;                
  uint32_t                   RESERVED4;            
  volatile uint32_t              FA1R;                 
  uint32_t                   RESERVED5[8];          
  CAN_FilterRegister_TypeDef sFilterRegister[28];  
} CAN_TypeDef;



 

typedef struct
{
  volatile uint32_t DR;          
  volatile uint8_t  IDR;         
  uint8_t       RESERVED0;   
  uint16_t      RESERVED1;   
  volatile uint32_t CR;          
} CRC_TypeDef;



 

typedef struct
{
  volatile uint32_t CR;        
  volatile uint32_t SWTRIGR;   
  volatile uint32_t DHR12R1;   
  volatile uint32_t DHR12L1;   
  volatile uint32_t DHR8R1;    
  volatile uint32_t DHR12R2;   
  volatile uint32_t DHR12L2;   
  volatile uint32_t DHR8R2;    
  volatile uint32_t DHR12RD;   
  volatile uint32_t DHR12LD;   
  volatile uint32_t DHR8RD;    
  volatile uint32_t DOR1;      
  volatile uint32_t DOR2;      
  volatile uint32_t SR;        
} DAC_TypeDef;



 

typedef struct
{
  volatile uint32_t IDCODE;   
  volatile uint32_t CR;       
  volatile uint32_t APB1FZ;   
  volatile uint32_t APB2FZ;   
}DBGMCU_TypeDef;



 

typedef struct
{
  volatile uint32_t CR;        
  volatile uint32_t SR;        
  volatile uint32_t RISR;      
  volatile uint32_t IER;       
  volatile uint32_t MISR;      
  volatile uint32_t ICR;       
  volatile uint32_t ESCR;      
  volatile uint32_t ESUR;      
  volatile uint32_t CWSTRTR;   
  volatile uint32_t CWSIZER;   
  volatile uint32_t DR;        
} DCMI_TypeDef;



 

typedef struct
{
  volatile uint32_t CR;      
  volatile uint32_t NDTR;    
  volatile uint32_t PAR;     
  volatile uint32_t M0AR;    
  volatile uint32_t M1AR;    
  volatile uint32_t FCR;     
} DMA_Stream_TypeDef;

typedef struct
{
  volatile uint32_t LISR;    
  volatile uint32_t HISR;    
  volatile uint32_t LIFCR;   
  volatile uint32_t HIFCR;   
} DMA_TypeDef;



 

typedef struct
{
  volatile uint32_t MACCR;
  volatile uint32_t MACFFR;
  volatile uint32_t MACHTHR;
  volatile uint32_t MACHTLR;
  volatile uint32_t MACMIIAR;
  volatile uint32_t MACMIIDR;
  volatile uint32_t MACFCR;
  volatile uint32_t MACVLANTR;              
  uint32_t      RESERVED0[2];
  volatile uint32_t MACRWUFFR;              
  volatile uint32_t MACPMTCSR;
  uint32_t      RESERVED1[2];
  volatile uint32_t MACSR;                  
  volatile uint32_t MACIMR;
  volatile uint32_t MACA0HR;
  volatile uint32_t MACA0LR;
  volatile uint32_t MACA1HR;
  volatile uint32_t MACA1LR;
  volatile uint32_t MACA2HR;
  volatile uint32_t MACA2LR;
  volatile uint32_t MACA3HR;
  volatile uint32_t MACA3LR;                
  uint32_t      RESERVED2[40];
  volatile uint32_t MMCCR;                  
  volatile uint32_t MMCRIR;
  volatile uint32_t MMCTIR;
  volatile uint32_t MMCRIMR;
  volatile uint32_t MMCTIMR;                
  uint32_t      RESERVED3[14];
  volatile uint32_t MMCTGFSCCR;             
  volatile uint32_t MMCTGFMSCCR;
  uint32_t      RESERVED4[5];
  volatile uint32_t MMCTGFCR;
  uint32_t      RESERVED5[10];
  volatile uint32_t MMCRFCECR;
  volatile uint32_t MMCRFAECR;
  uint32_t      RESERVED6[10];
  volatile uint32_t MMCRGUFCR;
  uint32_t      RESERVED7[334];
  volatile uint32_t PTPTSCR;
  volatile uint32_t PTPSSIR;
  volatile uint32_t PTPTSHR;
  volatile uint32_t PTPTSLR;
  volatile uint32_t PTPTSHUR;
  volatile uint32_t PTPTSLUR;
  volatile uint32_t PTPTSAR;
  volatile uint32_t PTPTTHR;
  volatile uint32_t PTPTTLR;
  volatile uint32_t RESERVED8;
  volatile uint32_t PTPTSSR;
  uint32_t      RESERVED9[565];
  volatile uint32_t DMABMR;
  volatile uint32_t DMATPDR;
  volatile uint32_t DMARPDR;
  volatile uint32_t DMARDLAR;
  volatile uint32_t DMATDLAR;
  volatile uint32_t DMASR;
  volatile uint32_t DMAOMR;
  volatile uint32_t DMAIER;
  volatile uint32_t DMAMFBOCR;
  volatile uint32_t DMARSWTR;
  uint32_t      RESERVED10[8];
  volatile uint32_t DMACHTDR;
  volatile uint32_t DMACHRDR;
  volatile uint32_t DMACHTBAR;
  volatile uint32_t DMACHRBAR;
} ETH_TypeDef;



 

typedef struct
{
  volatile uint32_t IMR;     
  volatile uint32_t EMR;     
  volatile uint32_t RTSR;    
  volatile uint32_t FTSR;    
  volatile uint32_t SWIER;   
  volatile uint32_t PR;      
} EXTI_TypeDef;



 

typedef struct
{
  volatile uint32_t ACR;       
  volatile uint32_t KEYR;      
  volatile uint32_t OPTKEYR;   
  volatile uint32_t SR;        
  volatile uint32_t CR;        
  volatile uint32_t OPTCR;     
} FLASH_TypeDef;



 

typedef struct
{
  volatile uint32_t BTCR[8];        
} FSMC_Bank1_TypeDef; 



 
  
typedef struct
{
  volatile uint32_t BWTR[7];     
} FSMC_Bank1E_TypeDef;



 
  
typedef struct
{
  volatile uint32_t PCR2;        
  volatile uint32_t SR2;         
  volatile uint32_t PMEM2;       
  volatile uint32_t PATT2;       
  uint32_t      RESERVED0;   
  volatile uint32_t ECCR2;       
} FSMC_Bank2_TypeDef;



 
  
typedef struct
{
  volatile uint32_t PCR3;        
  volatile uint32_t SR3;         
  volatile uint32_t PMEM3;       
  volatile uint32_t PATT3;       
  uint32_t      RESERVED0;   
  volatile uint32_t ECCR3;       
} FSMC_Bank3_TypeDef;



 
  
typedef struct
{
  volatile uint32_t PCR4;        
  volatile uint32_t SR4;         
  volatile uint32_t PMEM4;       
  volatile uint32_t PATT4;       
  volatile uint32_t PIO4;        
} FSMC_Bank4_TypeDef; 



 

typedef struct
{
  volatile uint32_t MODER;     
  volatile uint32_t OTYPER;    
  volatile uint32_t OSPEEDR;   
  volatile uint32_t PUPDR;     
  volatile uint32_t IDR;       
  volatile uint32_t ODR;       
  volatile uint16_t BSRRL;     
  volatile uint16_t BSRRH;     
  volatile uint32_t LCKR;      
  volatile uint32_t AFR[2];    
} GPIO_TypeDef;



 
  
typedef struct
{
  volatile uint32_t MEMRMP;        
  volatile uint32_t PMC;           
  volatile uint32_t EXTICR[4];     
  uint32_t      RESERVED[2];    
  volatile uint32_t CMPCR;         
} SYSCFG_TypeDef;



 

typedef struct
{
  volatile uint16_t CR1;         
  uint16_t      RESERVED0;   
  volatile uint16_t CR2;         
  uint16_t      RESERVED1;   
  volatile uint16_t OAR1;        
  uint16_t      RESERVED2;   
  volatile uint16_t OAR2;        
  uint16_t      RESERVED3;   
  volatile uint16_t DR;          
  uint16_t      RESERVED4;   
  volatile uint16_t SR1;         
  uint16_t      RESERVED5;   
  volatile uint16_t SR2;         
  uint16_t      RESERVED6;   
  volatile uint16_t CCR;         
  uint16_t      RESERVED7;   
  volatile uint16_t TRISE;       
  uint16_t      RESERVED8;   
} I2C_TypeDef;



 

typedef struct
{
  volatile uint32_t KR;    
  volatile uint32_t PR;    
  volatile uint32_t RLR;   
  volatile uint32_t SR;    
} IWDG_TypeDef;



 

typedef struct
{
  volatile uint32_t CR;    
  volatile uint32_t CSR;   
} PWR_TypeDef;



 

typedef struct
{
  volatile uint32_t CR;             
  volatile uint32_t PLLCFGR;        
  volatile uint32_t CFGR;           
  volatile uint32_t CIR;            
  volatile uint32_t AHB1RSTR;       
  volatile uint32_t AHB2RSTR;       
  volatile uint32_t AHB3RSTR;       
  uint32_t      RESERVED0;      
  volatile uint32_t APB1RSTR;       
  volatile uint32_t APB2RSTR;       
  uint32_t      RESERVED1[2];   
  volatile uint32_t AHB1ENR;        
  volatile uint32_t AHB2ENR;        
  volatile uint32_t AHB3ENR;        
  uint32_t      RESERVED2;      
  volatile uint32_t APB1ENR;        
  volatile uint32_t APB2ENR;        
  uint32_t      RESERVED3[2];   
  volatile uint32_t AHB1LPENR;      
  volatile uint32_t AHB2LPENR;      
  volatile uint32_t AHB3LPENR;      
  uint32_t      RESERVED4;      
  volatile uint32_t APB1LPENR;      
  volatile uint32_t APB2LPENR;      
  uint32_t      RESERVED5[2];   
  volatile uint32_t BDCR;           
  volatile uint32_t CSR;            
  uint32_t      RESERVED6[2];   
  volatile uint32_t SSCGR;          
  volatile uint32_t PLLI2SCFGR;     
} RCC_TypeDef;



 

typedef struct
{
  volatile uint32_t TR;       
  volatile uint32_t DR;       
  volatile uint32_t CR;       
  volatile uint32_t ISR;      
  volatile uint32_t PRER;     
  volatile uint32_t WUTR;     
  volatile uint32_t CALIBR;   
  volatile uint32_t ALRMAR;   
  volatile uint32_t ALRMBR;   
  volatile uint32_t WPR;      
  volatile uint32_t SSR;      
  volatile uint32_t SHIFTR;   
  volatile uint32_t TSTR;     
  volatile uint32_t TSDR;     
  volatile uint32_t TSSSR;    
  volatile uint32_t CALR;     
  volatile uint32_t TAFCR;    
  volatile uint32_t ALRMASSR; 
  volatile uint32_t ALRMBSSR; 
  uint32_t RESERVED7;     
  volatile uint32_t BKP0R;    
  volatile uint32_t BKP1R;    
  volatile uint32_t BKP2R;    
  volatile uint32_t BKP3R;    
  volatile uint32_t BKP4R;    
  volatile uint32_t BKP5R;    
  volatile uint32_t BKP6R;    
  volatile uint32_t BKP7R;    
  volatile uint32_t BKP8R;    
  volatile uint32_t BKP9R;    
  volatile uint32_t BKP10R;   
  volatile uint32_t BKP11R;   
  volatile uint32_t BKP12R;   
  volatile uint32_t BKP13R;   
  volatile uint32_t BKP14R;   
  volatile uint32_t BKP15R;   
  volatile uint32_t BKP16R;   
  volatile uint32_t BKP17R;   
  volatile uint32_t BKP18R;   
  volatile uint32_t BKP19R;   
} RTC_TypeDef;



 

typedef struct
{
  volatile uint32_t POWER;           
  volatile uint32_t CLKCR;           
  volatile uint32_t ARG;             
  volatile uint32_t CMD;             
  volatile const uint32_t  RESPCMD;         
  volatile const uint32_t  RESP1;           
  volatile const uint32_t  RESP2;           
  volatile const uint32_t  RESP3;           
  volatile const uint32_t  RESP4;           
  volatile uint32_t DTIMER;          
  volatile uint32_t DLEN;            
  volatile uint32_t DCTRL;           
  volatile const uint32_t  DCOUNT;          
  volatile const uint32_t  STA;             
  volatile uint32_t ICR;             
  volatile uint32_t MASK;            
  uint32_t      RESERVED0[2];    
  volatile const uint32_t  FIFOCNT;         
  uint32_t      RESERVED1[13];   
  volatile uint32_t FIFO;            
} SDIO_TypeDef;



 

typedef struct
{
  volatile uint16_t CR1;         
  uint16_t      RESERVED0;   
  volatile uint16_t CR2;         
  uint16_t      RESERVED1;   
  volatile uint16_t SR;          
  uint16_t      RESERVED2;   
  volatile uint16_t DR;          
  uint16_t      RESERVED3;   
  volatile uint16_t CRCPR;       
  uint16_t      RESERVED4;   
  volatile uint16_t RXCRCR;      
  uint16_t      RESERVED5;   
  volatile uint16_t TXCRCR;      
  uint16_t      RESERVED6;   
  volatile uint16_t I2SCFGR;     
  uint16_t      RESERVED7;   
  volatile uint16_t I2SPR;       
  uint16_t      RESERVED8;   
} SPI_TypeDef;



 

typedef struct
{
  volatile uint16_t CR1;          
  uint16_t      RESERVED0;    
  volatile uint16_t CR2;          
  uint16_t      RESERVED1;    
  volatile uint16_t SMCR;         
  uint16_t      RESERVED2;    
  volatile uint16_t DIER;         
  uint16_t      RESERVED3;    
  volatile uint16_t SR;           
  uint16_t      RESERVED4;    
  volatile uint16_t EGR;          
  uint16_t      RESERVED5;    
  volatile uint16_t CCMR1;        
  uint16_t      RESERVED6;    
  volatile uint16_t CCMR2;        
  uint16_t      RESERVED7;    
  volatile uint16_t CCER;         
  uint16_t      RESERVED8;    
  volatile uint32_t CNT;          
  volatile uint16_t PSC;          
  uint16_t      RESERVED9;    
  volatile uint32_t ARR;          
  volatile uint16_t RCR;          
  uint16_t      RESERVED10;   
  volatile uint32_t CCR1;         
  volatile uint32_t CCR2;         
  volatile uint32_t CCR3;         
  volatile uint32_t CCR4;         
  volatile uint16_t BDTR;         
  uint16_t      RESERVED11;   
  volatile uint16_t DCR;          
  uint16_t      RESERVED12;   
  volatile uint16_t DMAR;         
  uint16_t      RESERVED13;   
  volatile uint16_t OR;           
  uint16_t      RESERVED14;   
} TIM_TypeDef;



 
 
typedef struct
{
  volatile uint16_t SR;          
  uint16_t      RESERVED0;   
  volatile uint16_t DR;          
  uint16_t      RESERVED1;   
  volatile uint16_t BRR;         
  uint16_t      RESERVED2;   
  volatile uint16_t CR1;         
  uint16_t      RESERVED3;   
  volatile uint16_t CR2;         
  uint16_t      RESERVED4;   
  volatile uint16_t CR3;         
  uint16_t      RESERVED5;   
  volatile uint16_t GTPR;        
  uint16_t      RESERVED6;   
} USART_TypeDef;



 

typedef struct
{
  volatile uint32_t CR;    
  volatile uint32_t CFR;   
  volatile uint32_t SR;    
} WWDG_TypeDef;



 

typedef struct
{
  volatile uint32_t CR;      
  volatile uint32_t SR;      
  volatile uint32_t DR;      
  volatile uint32_t DOUT;    
  volatile uint32_t DMACR;   
  volatile uint32_t IMSCR;   
  volatile uint32_t RISR;    
  volatile uint32_t MISR;    
  volatile uint32_t K0LR;    
  volatile uint32_t K0RR;    
  volatile uint32_t K1LR;    
  volatile uint32_t K1RR;    
  volatile uint32_t K2LR;    
  volatile uint32_t K2RR;    
  volatile uint32_t K3LR;    
  volatile uint32_t K3RR;    
  volatile uint32_t IV0LR;   
  volatile uint32_t IV0RR;   
  volatile uint32_t IV1LR;   
  volatile uint32_t IV1RR;   
} CRYP_TypeDef;



 
  
typedef struct 
{
  volatile uint32_t CR;         
  volatile uint32_t DIN;        
  volatile uint32_t STR;        
  volatile uint32_t HR[5];      
  volatile uint32_t IMR;        
  volatile uint32_t SR;         
  uint32_t  RESERVED[52];   
  volatile uint32_t CSR[51];      
} HASH_TypeDef;



 
  
typedef struct 
{
  volatile uint32_t CR;   
  volatile uint32_t SR;   
  volatile uint32_t DR;   
} RNG_TypeDef;



 
  


 
#line 1037 "..\\52_STM32F4_System\\stm32f4xx.h"







 




 





 
#line 1083 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1100 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1137 "..\\52_STM32F4_System\\stm32f4xx.h"

 





 






 




 
  


   
#line 1244 "..\\52_STM32F4_System\\stm32f4xx.h"



 



 
  
  

 
    
 
 
 

 
 
 
 
 
 
#line 1273 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1299 "..\\52_STM32F4_System\\stm32f4xx.h"
  
 
#line 1325 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1363 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1405 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 


 


 


 


 
#line 1454 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1492 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1530 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1559 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 


 


 



 
#line 1595 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1617 "..\\52_STM32F4_System\\stm32f4xx.h"

 



 
 
 
 
 
 
 
#line 1638 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1649 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1667 "..\\52_STM32F4_System\\stm32f4xx.h"











 





 





 
#line 1705 "..\\52_STM32F4_System\\stm32f4xx.h"

 












 
#line 1726 "..\\52_STM32F4_System\\stm32f4xx.h"

 
 






 




 





 





 






 




 





 





 






   




 





 





 





 




 





 





 





 




 





 





 
 


 
#line 1866 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1883 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1900 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1917 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1951 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 1985 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2019 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2053 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2087 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2121 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2155 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2189 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2223 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2257 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2291 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2325 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2359 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2393 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2427 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2461 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2495 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2529 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2563 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2597 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2631 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2665 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2699 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2733 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2767 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2801 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2835 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 2869 "..\\52_STM32F4_System\\stm32f4xx.h"

 
 
 
 
 
 



 



 


 
 
 
 
 
 


#line 2906 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 2915 "..\\52_STM32F4_System\\stm32f4xx.h"
 





 


 


 


 



 
 
 
 
 
 









































 



 


 


 


 


 


 


 



 



 



 


 


 



 
 
 
 
 

 
 
 
 
 
 
#line 3051 "..\\52_STM32F4_System\\stm32f4xx.h"

 




 






 






 






 






 
 
 
 
 
  
#line 3126 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3145 "..\\52_STM32F4_System\\stm32f4xx.h"

  
#line 3156 "..\\52_STM32F4_System\\stm32f4xx.h"

  
#line 3178 "..\\52_STM32F4_System\\stm32f4xx.h"

  
#line 3200 "..\\52_STM32F4_System\\stm32f4xx.h"

  
#line 3222 "..\\52_STM32F4_System\\stm32f4xx.h"

  
#line 3244 "..\\52_STM32F4_System\\stm32f4xx.h"

 
 
 
 
 
 
#line 3271 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3293 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3315 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3337 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3359 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3381 "..\\52_STM32F4_System\\stm32f4xx.h"

 
 
 
 
 
 
#line 3397 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 3405 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3414 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3428 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3458 "..\\52_STM32F4_System\\stm32f4xx.h"

 
 
 
 
 
 











#line 3486 "..\\52_STM32F4_System\\stm32f4xx.h"

 











#line 3509 "..\\52_STM32F4_System\\stm32f4xx.h"

 











#line 3532 "..\\52_STM32F4_System\\stm32f4xx.h"

 











#line 3555 "..\\52_STM32F4_System\\stm32f4xx.h"

 








































 








































 








































 








































 


































 


































 


































 


































 



























 



























 



























 
#line 3952 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3961 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3970 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 3981 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 3991 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4001 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4011 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4022 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4032 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4042 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4052 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4063 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4073 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4083 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4093 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4104 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4114 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4124 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4134 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4145 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4155 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4165 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4175 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4186 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4196 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4206 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4216 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4227 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4237 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4247 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4257 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 
 
 
 
 
 
































































 
#line 4351 "..\\52_STM32F4_System\\stm32f4xx.h"

 
































































 
































































 
#line 4499 "..\\52_STM32F4_System\\stm32f4xx.h"
 
#line 4516 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4534 "..\\52_STM32F4_System\\stm32f4xx.h"
 
#line 4551 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4585 "..\\52_STM32F4_System\\stm32f4xx.h"

 
 
 
 
 
 
#line 4606 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4615 "..\\52_STM32F4_System\\stm32f4xx.h"

 



 





 
 
 
 
 
 
#line 4646 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4655 "..\\52_STM32F4_System\\stm32f4xx.h"







 



#line 4676 "..\\52_STM32F4_System\\stm32f4xx.h"



 



 


 
#line 4701 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4711 "..\\52_STM32F4_System\\stm32f4xx.h"

 




 


 
 
 
 
 
 


 





 


 



 
 
 
 
 
 












 
#line 4768 "..\\52_STM32F4_System\\stm32f4xx.h"




 


 
#line 4783 "..\\52_STM32F4_System\\stm32f4xx.h"
 


 
 
 
 
 
 



#line 4801 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4811 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4820 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4829 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 4840 "..\\52_STM32F4_System\\stm32f4xx.h"















 
 








 








 






#line 4890 "..\\52_STM32F4_System\\stm32f4xx.h"

 











 











 
#line 4922 "..\\52_STM32F4_System\\stm32f4xx.h"

 




















 
#line 4965 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 4981 "..\\52_STM32F4_System\\stm32f4xx.h"

 



  




 


 
#line 5018 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5031 "..\\52_STM32F4_System\\stm32f4xx.h"
 


 
#line 5055 "..\\52_STM32F4_System\\stm32f4xx.h"

 






 


 
#line 5090 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5105 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5129 "..\\52_STM32F4_System\\stm32f4xx.h"

 






 


 
#line 5164 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5179 "..\\52_STM32F4_System\\stm32f4xx.h"

 











 
#line 5203 "..\\52_STM32F4_System\\stm32f4xx.h"

 





 



 
 
 
 
 
 



 






 
 
 
 
 
 
#line 5263 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5293 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5321 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5338 "..\\52_STM32F4_System\\stm32f4xx.h"

 



 


 



 
#line 5391 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5433 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 



 
#line 5472 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5492 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 
#line 5510 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5530 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5538 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5546 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 


 


 


 


 


 


 


 


 


 


 


 


 


 


 


 


 


 


 
 
 
 
 
 




 












 


 






#line 5647 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 


 


 


 


 


 


 
















 


 
#line 5717 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5732 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5758 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 
 
 
 
 
 









#line 5790 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5798 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 5808 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 


 


 





















 




 
 
 
 
 
   




 

 


 






  
#line 5880 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 5892 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 5904 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 5916 "..\\52_STM32F4_System\\stm32f4xx.h"

 






  
#line 5934 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 5946 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 5958 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 5970 "..\\52_STM32F4_System\\stm32f4xx.h"

 




           


  
#line 5989 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 6001 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 6013 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 6025 "..\\52_STM32F4_System\\stm32f4xx.h"

 






  
#line 6042 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 6053 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 6064 "..\\52_STM32F4_System\\stm32f4xx.h"


  
#line 6075 "..\\52_STM32F4_System\\stm32f4xx.h"

   



 
 
 
 
 
 
















 









#line 6120 "..\\52_STM32F4_System\\stm32f4xx.h"

 

























 
#line 6163 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 6177 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 6187 "..\\52_STM32F4_System\\stm32f4xx.h"

 




























 





















 




























 





















 
#line 6306 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 


 


 


 


 


 


 
#line 6341 "..\\52_STM32F4_System\\stm32f4xx.h"





#line 6352 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 6360 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 6367 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 
#line 6378 "..\\52_STM32F4_System\\stm32f4xx.h"


 
 
 
 
 
 
#line 6396 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 



 
#line 6420 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 6429 "..\\52_STM32F4_System\\stm32f4xx.h"







 
#line 6449 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 6460 "..\\52_STM32F4_System\\stm32f4xx.h"



 
 
 
 
 
 
#line 6477 "..\\52_STM32F4_System\\stm32f4xx.h"



 
#line 6489 "..\\52_STM32F4_System\\stm32f4xx.h"







 



 
 
 
 
 
 



 









 
#line 6537 "..\\52_STM32F4_System\\stm32f4xx.h"
 


 






 
 
 
 
 
 
#line 6581 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 6597 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 
#line 6615 "..\\52_STM32F4_System\\stm32f4xx.h"
  
 


 
#line 6631 "..\\52_STM32F4_System\\stm32f4xx.h"

 



  


 








 

  
#line 6658 "..\\52_STM32F4_System\\stm32f4xx.h"

 






 



 


 


 
#line 6687 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 
#line 6702 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 
#line 6717 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 
 
 

 
#line 6732 "..\\52_STM32F4_System\\stm32f4xx.h"

 




 




 




 




 


 


 


 


 


 


 
 
 

 
#line 6785 "..\\52_STM32F4_System\\stm32f4xx.h"

#line 6792 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 



 


 



 


 


 


 



 
 
 

 
#line 6867 "..\\52_STM32F4_System\\stm32f4xx.h"

 


 


 


 


 




   
#line 6918 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 6944 "..\\52_STM32F4_System\\stm32f4xx.h"

 
#line 6961 "..\\52_STM32F4_System\\stm32f4xx.h"

 





 


 


 


 




 

 

  

#line 1 "..\\52_STM32F4_System\\stm32f4xx_conf.h"

























 

 



 
 
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


























 

 







 
#line 1 "..\\52_STM32F4_System\\stm32f4xx.h"










































 



 



 
    
#line 7019 "..\\52_STM32F4_System\\stm32f4xx.h"



 

  

 

 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"



 



  

 



  
typedef struct
{
  uint32_t ADC_Resolution;                
                                    
  FunctionalState ADC_ScanConvMode;       


  
  FunctionalState ADC_ContinuousConvMode; 

 
  uint32_t ADC_ExternalTrigConvEdge;      


 
  uint32_t ADC_ExternalTrigConv;          


 
  uint32_t ADC_DataAlign;                 

 
  uint8_t  ADC_NbrOfConversion;           


 
}ADC_InitTypeDef;
  


  
typedef struct 
{
  uint32_t ADC_Mode;                      

                                               
  uint32_t ADC_Prescaler;                 

 
  uint32_t ADC_DMAAccessMode;             


 
  uint32_t ADC_TwoSamplingDelay;          

 
  
}ADC_CommonInitTypeDef;


 



  






  
#line 141 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 157 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 173 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"
                                     


  




  
#line 214 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"
                                     


  




  
#line 231 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"
                                      


  




  
#line 248 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 288 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  






  




  
#line 327 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"





#line 351 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 375 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 391 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"
                                            


  




  
#line 432 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 448 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 470 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 484 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  
#line 498 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"
  
#line 506 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_adc.h"


  




  



  




  



  




  



  




  



  




  



  




  



  




  



  




  

 
   

   
void ADC_DeInit(void);

 
void ADC_Init(ADC_TypeDef* ADCx, ADC_InitTypeDef* ADC_InitStruct);
void ADC_StructInit(ADC_InitTypeDef* ADC_InitStruct);
void ADC_CommonInit(ADC_CommonInitTypeDef* ADC_CommonInitStruct);
void ADC_CommonStructInit(ADC_CommonInitTypeDef* ADC_CommonInitStruct);
void ADC_Cmd(ADC_TypeDef* ADCx, FunctionalState NewState);

 
void ADC_AnalogWatchdogCmd(ADC_TypeDef* ADCx, uint32_t ADC_AnalogWatchdog);
void ADC_AnalogWatchdogThresholdsConfig(ADC_TypeDef* ADCx, uint16_t HighThreshold,uint16_t LowThreshold);
void ADC_AnalogWatchdogSingleChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel);

 
void ADC_TempSensorVrefintCmd(FunctionalState NewState);
void ADC_VBATCmd(FunctionalState NewState);

 
void ADC_RegularChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime);
void ADC_SoftwareStartConv(ADC_TypeDef* ADCx);
FlagStatus ADC_GetSoftwareStartConvStatus(ADC_TypeDef* ADCx);
void ADC_EOCOnEachRegularChannelCmd(ADC_TypeDef* ADCx, FunctionalState NewState);
void ADC_ContinuousModeCmd(ADC_TypeDef* ADCx, FunctionalState NewState);
void ADC_DiscModeChannelCountConfig(ADC_TypeDef* ADCx, uint8_t Number);
void ADC_DiscModeCmd(ADC_TypeDef* ADCx, FunctionalState NewState);
uint16_t ADC_GetConversionValue(ADC_TypeDef* ADCx);
uint32_t ADC_GetMultiModeConversionValue(void);

 
void ADC_DMACmd(ADC_TypeDef* ADCx, FunctionalState NewState);
void ADC_DMARequestAfterLastTransferCmd(ADC_TypeDef* ADCx, FunctionalState NewState);
void ADC_MultiModeDMARequestAfterLastTransferCmd(FunctionalState NewState);

 
void ADC_InjectedChannelConfig(ADC_TypeDef* ADCx, uint8_t ADC_Channel, uint8_t Rank, uint8_t ADC_SampleTime);
void ADC_InjectedSequencerLengthConfig(ADC_TypeDef* ADCx, uint8_t Length);
void ADC_SetInjectedOffset(ADC_TypeDef* ADCx, uint8_t ADC_InjectedChannel, uint16_t Offset);
void ADC_ExternalTrigInjectedConvConfig(ADC_TypeDef* ADCx, uint32_t ADC_ExternalTrigInjecConv);
void ADC_ExternalTrigInjectedConvEdgeConfig(ADC_TypeDef* ADCx, uint32_t ADC_ExternalTrigInjecConvEdge);
void ADC_SoftwareStartInjectedConv(ADC_TypeDef* ADCx);
FlagStatus ADC_GetSoftwareStartInjectedConvCmdStatus(ADC_TypeDef* ADCx);
void ADC_AutoInjectedConvCmd(ADC_TypeDef* ADCx, FunctionalState NewState);
void ADC_InjectedDiscModeCmd(ADC_TypeDef* ADCx, FunctionalState NewState);
uint16_t ADC_GetInjectedConversionValue(ADC_TypeDef* ADCx, uint8_t ADC_InjectedChannel);

 
void ADC_ITConfig(ADC_TypeDef* ADCx, uint16_t ADC_IT, FunctionalState NewState);
FlagStatus ADC_GetFlagStatus(ADC_TypeDef* ADCx, uint8_t ADC_FLAG);
void ADC_ClearFlag(ADC_TypeDef* ADCx, uint8_t ADC_FLAG);
ITStatus ADC_GetITStatus(ADC_TypeDef* ADCx, uint16_t ADC_IT);
void ADC_ClearITPendingBit(ADC_TypeDef* ADCx, uint16_t ADC_IT);









  



  

 
#line 35 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"



 



 

 






 
typedef struct
{
  uint16_t CAN_Prescaler;   
 
  
  uint8_t CAN_Mode;         
 

  uint8_t CAN_SJW;          


 

  uint8_t CAN_BS1;          

 

  uint8_t CAN_BS2;          
 
  
  FunctionalState CAN_TTCM; 
 
  
  FunctionalState CAN_ABOM;  
 

  FunctionalState CAN_AWUM;  
 

  FunctionalState CAN_NART;  
 

  FunctionalState CAN_RFLM;  
 

  FunctionalState CAN_TXFP;  
 
} CAN_InitTypeDef;



 
typedef struct
{
  uint16_t CAN_FilterIdHigh;         

 

  uint16_t CAN_FilterIdLow;          

 

  uint16_t CAN_FilterMaskIdHigh;     


 

  uint16_t CAN_FilterMaskIdLow;      


 

  uint16_t CAN_FilterFIFOAssignment; 
 
  
  uint8_t CAN_FilterNumber;           

  uint8_t CAN_FilterMode;            
 

  uint8_t CAN_FilterScale;           
 

  FunctionalState CAN_FilterActivation; 
 
} CAN_FilterInitTypeDef;



 
typedef struct
{
  uint32_t StdId;  
 

  uint32_t ExtId;  
 

  uint8_t IDE;     

 

  uint8_t RTR;     

 

  uint8_t DLC;     

 

  uint8_t Data[8]; 
 
} CanTxMsg;



 
typedef struct
{
  uint32_t StdId;  
 

  uint32_t ExtId;  
 

  uint8_t IDE;     

 

  uint8_t RTR;     

 

  uint8_t DLC;     
 

  uint8_t Data[8]; 
 

  uint8_t FMI;     

 
} CanRxMsg;

 



 



 





 




 



 












 


 


   










 
  



   





 



 









 



 
#line 289 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"




 



 
#line 306 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"




 



 



 



 



 



 







 



 







 



 





 




 



 



 



 






 



 





 




 



 




 




 



 





 	






 



 






 



 



 	




 



 



 




 




                                                          
#line 481 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"


 



 

 

 

 




 
#line 505 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"

 



 

 





#line 526 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"








 

  


  


 
#line 549 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"

 



 






 





#line 574 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"

#line 581 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_can.h"


 



 

 
   

  
void CAN_DeInit(CAN_TypeDef* CANx);

  
uint8_t CAN_Init(CAN_TypeDef* CANx, CAN_InitTypeDef* CAN_InitStruct);
void CAN_FilterInit(CAN_FilterInitTypeDef* CAN_FilterInitStruct);
void CAN_StructInit(CAN_InitTypeDef* CAN_InitStruct);
void CAN_SlaveStartBank(uint8_t CAN_BankNumber); 
void CAN_DBGFreeze(CAN_TypeDef* CANx, FunctionalState NewState);
void CAN_TTComModeCmd(CAN_TypeDef* CANx, FunctionalState NewState);

 
uint8_t CAN_Transmit(CAN_TypeDef* CANx, CanTxMsg* TxMessage);
uint8_t CAN_TransmitStatus(CAN_TypeDef* CANx, uint8_t TransmitMailbox);
void CAN_CancelTransmit(CAN_TypeDef* CANx, uint8_t Mailbox);

 
void CAN_Receive(CAN_TypeDef* CANx, uint8_t FIFONumber, CanRxMsg* RxMessage);
void CAN_FIFORelease(CAN_TypeDef* CANx, uint8_t FIFONumber);
uint8_t CAN_MessagePending(CAN_TypeDef* CANx, uint8_t FIFONumber);

 
uint8_t CAN_OperatingModeRequest(CAN_TypeDef* CANx, uint8_t CAN_OperatingMode);
uint8_t CAN_Sleep(CAN_TypeDef* CANx);
uint8_t CAN_WakeUp(CAN_TypeDef* CANx);

 
uint8_t CAN_GetLastErrorCode(CAN_TypeDef* CANx);
uint8_t CAN_GetReceiveErrorCounter(CAN_TypeDef* CANx);
uint8_t CAN_GetLSBTransmitErrorCounter(CAN_TypeDef* CANx);

 
void CAN_ITConfig(CAN_TypeDef* CANx, uint32_t CAN_IT, FunctionalState NewState);
FlagStatus CAN_GetFlagStatus(CAN_TypeDef* CANx, uint32_t CAN_FLAG);
void CAN_ClearFlag(CAN_TypeDef* CANx, uint32_t CAN_FLAG);
ITStatus CAN_GetITStatus(CAN_TypeDef* CANx, uint32_t CAN_IT);
void CAN_ClearITPendingBit(CAN_TypeDef* CANx, uint32_t CAN_IT);









 



 

 
#line 36 "..\\52_STM32F4_System\\stm32f4xx_conf.h"


#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dac.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dac.h"



 



 

 



 

typedef struct
{
  uint32_t DAC_Trigger;                      
 

  uint32_t DAC_WaveGeneration;               

 

  uint32_t DAC_LFSRUnmask_TriangleAmplitude; 

 

  uint32_t DAC_OutputBuffer;                 
 
}DAC_InitTypeDef;

 



 



 

#line 89 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dac.h"




#line 102 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dac.h"



 



 

#line 117 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dac.h"


 



 

#line 149 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dac.h"

#line 174 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dac.h"


 



 







 



 







 



 

#line 212 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dac.h"


 



 







 



 




 
  


    





  



  
  





 



 

 
   

   
void DAC_DeInit(void);

 
void DAC_Init(uint32_t DAC_Channel, DAC_InitTypeDef* DAC_InitStruct);
void DAC_StructInit(DAC_InitTypeDef* DAC_InitStruct);
void DAC_Cmd(uint32_t DAC_Channel, FunctionalState NewState);
void DAC_SoftwareTriggerCmd(uint32_t DAC_Channel, FunctionalState NewState);
void DAC_DualSoftwareTriggerCmd(FunctionalState NewState);
void DAC_WaveGenerationCmd(uint32_t DAC_Channel, uint32_t DAC_Wave, FunctionalState NewState);
void DAC_SetChannel1Data(uint32_t DAC_Align, uint16_t Data);
void DAC_SetChannel2Data(uint32_t DAC_Align, uint16_t Data);
void DAC_SetDualChannelData(uint32_t DAC_Align, uint16_t Data2, uint16_t Data1);
uint16_t DAC_GetDataOutputValue(uint32_t DAC_Channel);

 
void DAC_DMACmd(uint32_t DAC_Channel, FunctionalState NewState);

 
void DAC_ITConfig(uint32_t DAC_Channel, uint32_t DAC_IT, FunctionalState NewState);
FlagStatus DAC_GetFlagStatus(uint32_t DAC_Channel, uint32_t DAC_FLAG);
void DAC_ClearFlag(uint32_t DAC_Channel, uint32_t DAC_FLAG);
ITStatus DAC_GetITStatus(uint32_t DAC_Channel, uint32_t DAC_IT);
void DAC_ClearITPendingBit(uint32_t DAC_Channel, uint32_t DAC_IT);









 



 

 
#line 39 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dbgmcu.h"

























 

 







 
#line 38 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dbgmcu.h"



 



  

 
 



  





#line 76 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dbgmcu.h"

#line 83 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dbgmcu.h"


  

 
  
uint32_t DBGMCU_GetREVID(void);
uint32_t DBGMCU_GetDEVID(void);
void DBGMCU_Config(uint32_t DBGMCU_Periph, FunctionalState NewState);
void DBGMCU_APB1PeriphConfig(uint32_t DBGMCU_Periph, FunctionalState NewState);
void DBGMCU_APB2PeriphConfig(uint32_t DBGMCU_Periph, FunctionalState NewState);









  



  

 
#line 40 "..\\52_STM32F4_System\\stm32f4xx_conf.h"

#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"


























  

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"



 



 

 



 

typedef struct
{
  uint32_t DMA_Channel;            
 
 
  uint32_t DMA_PeripheralBaseAddr;  

  uint32_t DMA_Memory0BaseAddr;    

 

  uint32_t DMA_DIR;                

 

  uint32_t DMA_BufferSize;         

 

  uint32_t DMA_PeripheralInc;      
 

  uint32_t DMA_MemoryInc;          
 

  uint32_t DMA_PeripheralDataSize; 
 

  uint32_t DMA_MemoryDataSize;     
 

  uint32_t DMA_Mode;               


 

  uint32_t DMA_Priority;           
 

  uint32_t DMA_FIFOMode;          


 

  uint32_t DMA_FIFOThreshold;      
 

  uint32_t DMA_MemoryBurst;        


 

  uint32_t DMA_PeripheralBurst;    


   
}DMA_InitTypeDef;

 



 

#line 134 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"






  
#line 149 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"

#line 158 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"


  




  









  




  



  




  







  




  







  




  









  




  









  




  







  




  











  




  







  




  











  




  











  




  











  




 
#line 346 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"

#line 353 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"


  



 
#line 400 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"




#line 424 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"


  




  









  




  
#line 487 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"





#line 512 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_dma.h"


  




  







  




  







  




  






  



  

 
  

  
void DMA_DeInit(DMA_Stream_TypeDef* DMAy_Streamx);

 
void DMA_Init(DMA_Stream_TypeDef* DMAy_Streamx, DMA_InitTypeDef* DMA_InitStruct);
void DMA_StructInit(DMA_InitTypeDef* DMA_InitStruct);
void DMA_Cmd(DMA_Stream_TypeDef* DMAy_Streamx, FunctionalState NewState);

 
void DMA_PeriphIncOffsetSizeConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_Pincos);
void DMA_FlowControllerConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_FlowCtrl);

 
void DMA_SetCurrDataCounter(DMA_Stream_TypeDef* DMAy_Streamx, uint16_t Counter);
uint16_t DMA_GetCurrDataCounter(DMA_Stream_TypeDef* DMAy_Streamx);

 
void DMA_DoubleBufferModeConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t Memory1BaseAddr,
                                uint32_t DMA_CurrentMemory);
void DMA_DoubleBufferModeCmd(DMA_Stream_TypeDef* DMAy_Streamx, FunctionalState NewState);
void DMA_MemoryTargetConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t MemoryBaseAddr,
                            uint32_t DMA_MemoryTarget);
uint32_t DMA_GetCurrentMemoryTarget(DMA_Stream_TypeDef* DMAy_Streamx);

 
FunctionalState DMA_GetCmdStatus(DMA_Stream_TypeDef* DMAy_Streamx);
uint32_t DMA_GetFIFOStatus(DMA_Stream_TypeDef* DMAy_Streamx);
FlagStatus DMA_GetFlagStatus(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_FLAG);
void DMA_ClearFlag(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_FLAG);
void DMA_ITConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_IT, FunctionalState NewState);
ITStatus DMA_GetITStatus(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_IT);
void DMA_ClearITPendingBit(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_IT);









 



 


 
#line 42 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_exti.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_exti.h"



 



 

 



 

typedef enum
{
  EXTI_Mode_Interrupt = 0x00,
  EXTI_Mode_Event = 0x04
}EXTIMode_TypeDef;





 

typedef enum
{
  EXTI_Trigger_Rising = 0x08,
  EXTI_Trigger_Falling = 0x0C,  
  EXTI_Trigger_Rising_Falling = 0x10
}EXTITrigger_TypeDef;






 

typedef struct
{
  uint32_t EXTI_Line;               
 
   
  EXTIMode_TypeDef EXTI_Mode;       
 

  EXTITrigger_TypeDef EXTI_Trigger; 
 

  FunctionalState EXTI_LineCmd;     
  
}EXTI_InitTypeDef;

 



 



 

#line 128 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_exti.h"
                                          


#line 143 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_exti.h"
                    


 



 

 
 

 
void EXTI_DeInit(void);

 
void EXTI_Init(EXTI_InitTypeDef* EXTI_InitStruct);
void EXTI_StructInit(EXTI_InitTypeDef* EXTI_InitStruct);
void EXTI_GenerateSWInterrupt(uint32_t EXTI_Line);

 
FlagStatus EXTI_GetFlagStatus(uint32_t EXTI_Line);
void EXTI_ClearFlag(uint32_t EXTI_Line);
ITStatus EXTI_GetITStatus(uint32_t EXTI_Line);
void EXTI_ClearITPendingBit(uint32_t EXTI_Line);









 



 

 
#line 43 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_flash.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_flash.h"



 



  

 


  
typedef enum
{ 
  FLASH_BUSY = 1,
  FLASH_ERROR_PGS,
  FLASH_ERROR_PGP,
  FLASH_ERROR_PGA,
  FLASH_ERROR_WRP,
  FLASH_ERROR_PROGRAM,
  FLASH_ERROR_OPERATION,
  FLASH_COMPLETE
}FLASH_Status;

 



   



  
#line 81 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_flash.h"

#line 90 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_flash.h"


  



  











  



  
#line 133 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_flash.h"


  



  
#line 153 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_flash.h"




 



 


  
 





  



  





  



  





  




  





 
  


   
#line 213 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_flash.h"


 



  





  



  
#line 242 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_flash.h"


 



 







  



  







  



  



  






  

 
  
 
 
void FLASH_SetLatency(uint32_t FLASH_Latency);
void FLASH_PrefetchBufferCmd(FunctionalState NewState);
void FLASH_InstructionCacheCmd(FunctionalState NewState);
void FLASH_DataCacheCmd(FunctionalState NewState);
void FLASH_InstructionCacheReset(void);
void FLASH_DataCacheReset(void);

    
void FLASH_Unlock(void);
void FLASH_Lock(void);
FLASH_Status FLASH_EraseSector(uint32_t FLASH_Sector, uint8_t VoltageRange);
FLASH_Status FLASH_EraseAllSectors(uint8_t VoltageRange);
FLASH_Status FLASH_ProgramDoubleWord(uint32_t Address, uint64_t Data);
FLASH_Status FLASH_ProgramWord(uint32_t Address, uint32_t Data);
FLASH_Status FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data);
FLASH_Status FLASH_ProgramByte(uint32_t Address, uint8_t Data);

  
void FLASH_OB_Unlock(void);
void FLASH_OB_Lock(void);
void FLASH_OB_WRPConfig(uint32_t OB_WRP, FunctionalState NewState);
void FLASH_OB_RDPConfig(uint8_t OB_RDP);
void FLASH_OB_UserConfig(uint8_t OB_IWDG, uint8_t OB_STOP, uint8_t OB_STDBY);
void FLASH_OB_BORConfig(uint8_t OB_BOR);
FLASH_Status FLASH_OB_Launch(void);
uint8_t FLASH_OB_GetUser(void);
uint16_t FLASH_OB_GetWRP(void);
FlagStatus FLASH_OB_GetRDP(void);
uint8_t FLASH_OB_GetBOR(void);

 
void FLASH_ITConfig(uint32_t FLASH_IT, FunctionalState NewState);
FlagStatus FLASH_GetFlagStatus(uint32_t FLASH_FLAG);
void FLASH_ClearFlag(uint32_t FLASH_FLAG);
FLASH_Status FLASH_GetStatus(void);
FLASH_Status FLASH_WaitForLastOperation(void);









  



  

 
#line 44 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_fsmc.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_fsmc.h"



 



 

 



 
typedef struct
{
  uint32_t FSMC_AddressSetupTime;       


 

  uint32_t FSMC_AddressHoldTime;        


 

  uint32_t FSMC_DataSetupTime;          


 

  uint32_t FSMC_BusTurnAroundDuration;  


 

  uint32_t FSMC_CLKDivision;            

 

  uint32_t FSMC_DataLatency;            





 

  uint32_t FSMC_AccessMode;             
 
}FSMC_NORSRAMTimingInitTypeDef;



 
typedef struct
{
  uint32_t FSMC_Bank;                
 

  uint32_t FSMC_DataAddressMux;      

 

  uint32_t FSMC_MemoryType;          

 

  uint32_t FSMC_MemoryDataWidth;     
 

  uint32_t FSMC_BurstAccessMode;     

 

  uint32_t FSMC_AsynchronousWait;     

                                           

  uint32_t FSMC_WaitSignalPolarity;  

 

  uint32_t FSMC_WrapMode;            

 

  uint32_t FSMC_WaitSignalActive;    


 

  uint32_t FSMC_WriteOperation;      
 

  uint32_t FSMC_WaitSignal;          

 

  uint32_t FSMC_ExtendedMode;        
 

  uint32_t FSMC_WriteBurst;          
  

  FSMC_NORSRAMTimingInitTypeDef* FSMC_ReadWriteTimingStruct;    

  FSMC_NORSRAMTimingInitTypeDef* FSMC_WriteTimingStruct;            
}FSMC_NORSRAMInitTypeDef;



 
typedef struct
{
  uint32_t FSMC_SetupTime;      



 

  uint32_t FSMC_WaitSetupTime;  



 

  uint32_t FSMC_HoldSetupTime;  




 

  uint32_t FSMC_HiZSetupTime;   



 
}FSMC_NAND_PCCARDTimingInitTypeDef;



 
typedef struct
{
  uint32_t FSMC_Bank;              
 

  uint32_t FSMC_Waitfeature;      
 

  uint32_t FSMC_MemoryDataWidth;  
 

  uint32_t FSMC_ECC;              
 

  uint32_t FSMC_ECCPageSize;      
 

  uint32_t FSMC_TCLRSetupTime;    

 

  uint32_t FSMC_TARSetupTime;     

  

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_CommonSpaceTimingStruct;     

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_AttributeSpaceTimingStruct;  
}FSMC_NANDInitTypeDef;



 

typedef struct
{
  uint32_t FSMC_Waitfeature;    
 

  uint32_t FSMC_TCLRSetupTime;  

 

  uint32_t FSMC_TARSetupTime;   

  

  
  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_CommonSpaceTimingStruct;  

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_AttributeSpaceTimingStruct;    
  
  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_IOSpaceTimingStruct;    
}FSMC_PCCARDInitTypeDef;

 



 



 






 



   




 



     



 



















 



 







 



 

#line 314 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_fsmc.h"


 



 







 



 







 
    


 






 



 






 



 






 



 






 



 






 



 






 



 







 



 







 



 



 



 



 



 



 



 



 



 



 



 



 



 
#line 491 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_fsmc.h"


 



 
  


 



 






 




 






 



 
#line 541 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_fsmc.h"


 



 



 



 



 



 



 



 



 



 



 



 



 



 
#line 603 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_fsmc.h"


 



 
#line 618 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_fsmc.h"




 



 



 

 
  

 
void FSMC_NORSRAMDeInit(uint32_t FSMC_Bank);
void FSMC_NORSRAMInit(FSMC_NORSRAMInitTypeDef* FSMC_NORSRAMInitStruct);
void FSMC_NORSRAMStructInit(FSMC_NORSRAMInitTypeDef* FSMC_NORSRAMInitStruct);
void FSMC_NORSRAMCmd(uint32_t FSMC_Bank, FunctionalState NewState);

 
void FSMC_NANDDeInit(uint32_t FSMC_Bank);
void FSMC_NANDInit(FSMC_NANDInitTypeDef* FSMC_NANDInitStruct);
void FSMC_NANDStructInit(FSMC_NANDInitTypeDef* FSMC_NANDInitStruct);
void FSMC_NANDCmd(uint32_t FSMC_Bank, FunctionalState NewState);
void FSMC_NANDECCCmd(uint32_t FSMC_Bank, FunctionalState NewState);
uint32_t FSMC_GetECC(uint32_t FSMC_Bank);

 
void FSMC_PCCARDDeInit(void);
void FSMC_PCCARDInit(FSMC_PCCARDInitTypeDef* FSMC_PCCARDInitStruct);
void FSMC_PCCARDStructInit(FSMC_PCCARDInitTypeDef* FSMC_PCCARDInitStruct);
void FSMC_PCCARDCmd(FunctionalState NewState);

 
void FSMC_ITConfig(uint32_t FSMC_Bank, uint32_t FSMC_IT, FunctionalState NewState);
FlagStatus FSMC_GetFlagStatus(uint32_t FSMC_Bank, uint32_t FSMC_FLAG);
void FSMC_ClearFlag(uint32_t FSMC_Bank, uint32_t FSMC_FLAG);
ITStatus FSMC_GetITStatus(uint32_t FSMC_Bank, uint32_t FSMC_IT);
void FSMC_ClearITPendingBit(uint32_t FSMC_Bank, uint32_t FSMC_IT);








 



  

 
#line 45 "..\\52_STM32F4_System\\stm32f4xx_conf.h"

#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_gpio.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_gpio.h"



 



  

 

#line 59 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_gpio.h"
                                                                


    
typedef enum
{ 
  GPIO_Mode_IN   = 0x00,  
  GPIO_Mode_OUT  = 0x01,  
  GPIO_Mode_AF   = 0x02,  
  GPIO_Mode_AN   = 0x03   
}GPIOMode_TypeDef;





   
typedef enum
{ 
  GPIO_OType_PP = 0x00,
  GPIO_OType_OD = 0x01
}GPIOOType_TypeDef;





   
typedef enum
{ 
  GPIO_Speed_2MHz   = 0x00,  
  GPIO_Speed_25MHz  = 0x01,  
  GPIO_Speed_50MHz  = 0x02,  
  GPIO_Speed_100MHz = 0x03   
}GPIOSpeed_TypeDef;





  
typedef enum
{ 
  GPIO_PuPd_NOPULL = 0x00,
  GPIO_PuPd_UP     = 0x01,
  GPIO_PuPd_DOWN   = 0x02
}GPIOPuPd_TypeDef;





  
typedef enum
{ 
  Bit_RESET = 0,
  Bit_SET
}BitAction;





  
typedef struct
{
  uint32_t GPIO_Pin;              
 

  GPIOMode_TypeDef GPIO_Mode;     
 

  GPIOSpeed_TypeDef GPIO_Speed;   
 

  GPIOOType_TypeDef GPIO_OType;   
 

  GPIOPuPd_TypeDef GPIO_PuPd;     
 
}GPIO_InitTypeDef;

 



  



  
#line 167 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_gpio.h"

#line 185 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_gpio.h"


  




  
#line 209 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_gpio.h"

#line 226 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_gpio.h"


  



  


  








  





  






  







  






  





  




  







  






  








  





  




  






  




  


#line 351 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_gpio.h"


  



 
    








 



 

 
  

 
void GPIO_DeInit(GPIO_TypeDef* GPIOx);

 
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);
void GPIO_StructInit(GPIO_InitTypeDef* GPIO_InitStruct);
void GPIO_PinLockConfig(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

 
uint8_t GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
uint16_t GPIO_ReadInputData(GPIO_TypeDef* GPIOx);
uint8_t GPIO_ReadOutputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
uint16_t GPIO_ReadOutputData(GPIO_TypeDef* GPIOx);
void GPIO_SetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void GPIO_ResetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void GPIO_WriteBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, BitAction BitVal);
void GPIO_Write(GPIO_TypeDef* GPIOx, uint16_t PortVal);
void GPIO_ToggleBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

 
void GPIO_PinAFConfig(GPIO_TypeDef* GPIOx, uint16_t GPIO_PinSource, uint8_t GPIO_AF);









  



  

 
#line 47 "..\\52_STM32F4_System\\stm32f4xx_conf.h"

#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_iwdg.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_iwdg.h"



 



 

 
 



 
  


 






 



 
#line 83 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_iwdg.h"


 



 






 



 

 
 

 
void IWDG_WriteAccessCmd(uint16_t IWDG_WriteAccess);
void IWDG_SetPrescaler(uint8_t IWDG_Prescaler);
void IWDG_SetReload(uint16_t Reload);
void IWDG_ReloadCounter(void);

 
void IWDG_Enable(void);

 
FlagStatus IWDG_GetFlagStatus(uint16_t IWDG_FLAG);









 



 

 
#line 49 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_pwr.h"


























  

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_pwr.h"



 



  

 
 



  



  

#line 67 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_pwr.h"







 

  


 







 



 







 




 


 



 









 



 








 



 

 
  

  
void PWR_DeInit(void);

  
void PWR_BackupAccessCmd(FunctionalState NewState);

  
void PWR_PVDLevelConfig(uint32_t PWR_PVDLevel);
void PWR_PVDCmd(FunctionalState NewState);

  
void PWR_WakeUpPinCmd(FunctionalState NewState);

  
void PWR_BackupRegulatorCmd(FunctionalState NewState);
void PWR_MainRegulatorModeConfig(uint32_t PWR_Regulator_Voltage);

  
void PWR_FlashPowerDownCmd(FunctionalState NewState);

  
void PWR_EnterSTOPMode(uint32_t PWR_Regulator, uint8_t PWR_STOPEntry);
void PWR_EnterSTANDBYMode(void);

  
FlagStatus PWR_GetFlagStatus(uint32_t PWR_FLAG);
void PWR_ClearFlag(uint32_t PWR_FLAG);









 



 

 
#line 50 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"

























 

 







 
#line 38 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"



 



  

 
typedef struct
{
  uint32_t SYSCLK_Frequency;  
  uint32_t HCLK_Frequency;    
  uint32_t PCLK1_Frequency;   
  uint32_t PCLK2_Frequency;   
}RCC_ClocksTypeDef;

 



 
  


 







  
  


 
#line 85 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"
 




  
  


 
#line 101 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


 
#line 122 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


 
#line 137 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


 
#line 157 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


 







  
  


 
#line 240 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


 






  
  


  
#line 284 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


   
#line 297 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


  




  
  


  
#line 337 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


  
#line 360 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  
  


 
#line 378 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"
                                   





  
  


 
#line 400 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"
                                   





  
  


 
#line 432 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rcc.h"


  



  

 
  

 
void RCC_DeInit(void);

 
void RCC_HSEConfig(uint8_t RCC_HSE);
ErrorStatus RCC_WaitForHSEStartUp(void);
void RCC_AdjustHSICalibrationValue(uint8_t HSICalibrationValue);
void RCC_HSICmd(FunctionalState NewState);
void RCC_LSEConfig(uint8_t RCC_LSE);
void RCC_LSICmd(FunctionalState NewState);

void RCC_PLLConfig(uint32_t RCC_PLLSource, uint32_t PLLM, uint32_t PLLN, uint32_t PLLP, uint32_t PLLQ);
void RCC_PLLCmd(FunctionalState NewState);
void RCC_PLLI2SConfig(uint32_t PLLI2SN, uint32_t PLLI2SR);
void RCC_PLLI2SCmd(FunctionalState NewState);

void RCC_ClockSecuritySystemCmd(FunctionalState NewState);
void RCC_MCO1Config(uint32_t RCC_MCO1Source, uint32_t RCC_MCO1Div);
void RCC_MCO2Config(uint32_t RCC_MCO2Source, uint32_t RCC_MCO2Div);

 
void RCC_SYSCLKConfig(uint32_t RCC_SYSCLKSource);
uint8_t RCC_GetSYSCLKSource(void);
void RCC_HCLKConfig(uint32_t RCC_SYSCLK);
void RCC_PCLK1Config(uint32_t RCC_HCLK);
void RCC_PCLK2Config(uint32_t RCC_HCLK);
void RCC_GetClocksFreq(RCC_ClocksTypeDef* RCC_Clocks);

 
void RCC_RTCCLKConfig(uint32_t RCC_RTCCLKSource);
void RCC_RTCCLKCmd(FunctionalState NewState);
void RCC_BackupResetCmd(FunctionalState NewState);
void RCC_I2SCLKConfig(uint32_t RCC_I2SCLKSource); 

void RCC_AHB1PeriphClockCmd(uint32_t RCC_AHB1Periph, FunctionalState NewState);
void RCC_AHB2PeriphClockCmd(uint32_t RCC_AHB2Periph, FunctionalState NewState);
void RCC_AHB3PeriphClockCmd(uint32_t RCC_AHB3Periph, FunctionalState NewState);
void RCC_APB1PeriphClockCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);
void RCC_APB2PeriphClockCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);

void RCC_AHB1PeriphResetCmd(uint32_t RCC_AHB1Periph, FunctionalState NewState);
void RCC_AHB2PeriphResetCmd(uint32_t RCC_AHB2Periph, FunctionalState NewState);
void RCC_AHB3PeriphResetCmd(uint32_t RCC_AHB3Periph, FunctionalState NewState);
void RCC_APB1PeriphResetCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);
void RCC_APB2PeriphResetCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);

void RCC_AHB1PeriphClockLPModeCmd(uint32_t RCC_AHB1Periph, FunctionalState NewState);
void RCC_AHB2PeriphClockLPModeCmd(uint32_t RCC_AHB2Periph, FunctionalState NewState);
void RCC_AHB3PeriphClockLPModeCmd(uint32_t RCC_AHB3Periph, FunctionalState NewState);
void RCC_APB1PeriphClockLPModeCmd(uint32_t RCC_APB1Periph, FunctionalState NewState);
void RCC_APB2PeriphClockLPModeCmd(uint32_t RCC_APB2Periph, FunctionalState NewState);

 
void RCC_ITConfig(uint8_t RCC_IT, FunctionalState NewState);
FlagStatus RCC_GetFlagStatus(uint8_t RCC_FLAG);
void RCC_ClearFlag(void);
ITStatus RCC_GetITStatus(uint8_t RCC_IT);
void RCC_ClearITPendingBit(uint8_t RCC_IT);









  



  

 
#line 51 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rng.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rng.h"



 



  

 
  



 
  


  











  



   







  



  

 
  

  
void RNG_DeInit(void);

 
void RNG_Cmd(FunctionalState NewState);

 
uint32_t RNG_GetRandomNumber(void);

 
void RNG_ITConfig(FunctionalState NewState);
FlagStatus RNG_GetFlagStatus(uint8_t RNG_FLAG);
void RNG_ClearFlag(uint8_t RNG_FLAG);
ITStatus RNG_GetITStatus(uint8_t RNG_IT);
void RNG_ClearITPendingBit(uint8_t RNG_IT);









  



  

 
#line 52 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"



 



  

 



  
typedef struct
{
  uint32_t RTC_HourFormat;   
 
  
  uint32_t RTC_AsynchPrediv; 
 
  
  uint32_t RTC_SynchPrediv;  
 
}RTC_InitTypeDef;



 
typedef struct
{
  uint8_t RTC_Hours;    


 

  uint8_t RTC_Minutes;  
 
  
  uint8_t RTC_Seconds;  
 

  uint8_t RTC_H12;      
 
}RTC_TimeTypeDef; 



 
typedef struct
{
  uint8_t RTC_WeekDay; 
 
  
  uint8_t RTC_Month;   
 

  uint8_t RTC_Date;     
 
  
  uint8_t RTC_Year;     
 
}RTC_DateTypeDef;



 
typedef struct
{
  RTC_TimeTypeDef RTC_AlarmTime;      

  uint32_t RTC_AlarmMask;            
 

  uint32_t RTC_AlarmDateWeekDaySel;  
 
  
  uint8_t RTC_AlarmDateWeekDay;      



 
}RTC_AlarmTypeDef;

 



  




  






  



  

 


  




  




  



  







  



  






  



  




  



  

 
#line 211 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"



  



  
  
#line 234 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"


  




  
#line 250 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"



  




  








  




  
#line 280 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"



  



  







  

  

  
#line 349 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"


  



  





  



  
#line 379 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"


  



  






  



  




 







  



  






  




  








  

 

  






  



  
#line 459 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"
                                          


  



  
#line 474 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"



  



  




 



  











  



  
#line 515 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"



  



  


#line 535 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"


  



  
#line 566 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"



 

  

  
#line 582 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"







 



  





 



  






  



  






  



  







  



  






  



  




 



 

#line 699 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"


  



  






  



  
#line 739 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"


  



  
#line 752 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_rtc.h"









  



  





  



  

 
  

 
ErrorStatus RTC_DeInit(void);

 
ErrorStatus RTC_Init(RTC_InitTypeDef* RTC_InitStruct);
void RTC_StructInit(RTC_InitTypeDef* RTC_InitStruct);
void RTC_WriteProtectionCmd(FunctionalState NewState);
ErrorStatus RTC_EnterInitMode(void);
void RTC_ExitInitMode(void);
ErrorStatus RTC_WaitForSynchro(void);
ErrorStatus RTC_RefClockCmd(FunctionalState NewState);
void RTC_BypassShadowCmd(FunctionalState NewState);

 
ErrorStatus RTC_SetTime(uint32_t RTC_Format, RTC_TimeTypeDef* RTC_TimeStruct);
void RTC_TimeStructInit(RTC_TimeTypeDef* RTC_TimeStruct);
void RTC_GetTime(uint32_t RTC_Format, RTC_TimeTypeDef* RTC_TimeStruct);
uint32_t RTC_GetSubSecond(void);
ErrorStatus RTC_SetDate(uint32_t RTC_Format, RTC_DateTypeDef* RTC_DateStruct);
void RTC_DateStructInit(RTC_DateTypeDef* RTC_DateStruct);
void RTC_GetDate(uint32_t RTC_Format, RTC_DateTypeDef* RTC_DateStruct);

 
void RTC_SetAlarm(uint32_t RTC_Format, uint32_t RTC_Alarm, RTC_AlarmTypeDef* RTC_AlarmStruct);
void RTC_AlarmStructInit(RTC_AlarmTypeDef* RTC_AlarmStruct);
void RTC_GetAlarm(uint32_t RTC_Format, uint32_t RTC_Alarm, RTC_AlarmTypeDef* RTC_AlarmStruct);
ErrorStatus RTC_AlarmCmd(uint32_t RTC_Alarm, FunctionalState NewState);
void RTC_AlarmSubSecondConfig(uint32_t RTC_Alarm, uint32_t RTC_AlarmSubSecondValue, uint32_t RTC_AlarmSubSecondMask);
uint32_t RTC_GetAlarmSubSecond(uint32_t RTC_Alarm);

 
void RTC_WakeUpClockConfig(uint32_t RTC_WakeUpClock);
void RTC_SetWakeUpCounter(uint32_t RTC_WakeUpCounter);
uint32_t RTC_GetWakeUpCounter(void);
ErrorStatus RTC_WakeUpCmd(FunctionalState NewState);

 
void RTC_DayLightSavingConfig(uint32_t RTC_DayLightSaving, uint32_t RTC_StoreOperation);
uint32_t RTC_GetStoreOperation(void);

 
void RTC_OutputConfig(uint32_t RTC_Output, uint32_t RTC_OutputPolarity);

 
ErrorStatus RTC_CoarseCalibConfig(uint32_t RTC_CalibSign, uint32_t Value);
ErrorStatus RTC_CoarseCalibCmd(FunctionalState NewState);
void RTC_CalibOutputCmd(FunctionalState NewState);
void RTC_CalibOutputConfig(uint32_t RTC_CalibOutput);
ErrorStatus RTC_SmoothCalibConfig(uint32_t RTC_SmoothCalibPeriod, 
                                  uint32_t RTC_SmoothCalibPlusPulses,
                                  uint32_t RTC_SmouthCalibMinusPulsesValue);

 
void RTC_TimeStampCmd(uint32_t RTC_TimeStampEdge, FunctionalState NewState);
void RTC_GetTimeStamp(uint32_t RTC_Format, RTC_TimeTypeDef* RTC_StampTimeStruct,
                                      RTC_DateTypeDef* RTC_StampDateStruct);
uint32_t RTC_GetTimeStampSubSecond(void);

 
void RTC_TamperTriggerConfig(uint32_t RTC_Tamper, uint32_t RTC_TamperTrigger);
void RTC_TamperCmd(uint32_t RTC_Tamper, FunctionalState NewState);
void RTC_TamperFilterConfig(uint32_t RTC_TamperFilter);
void RTC_TamperSamplingFreqConfig(uint32_t RTC_TamperSamplingFreq);
void RTC_TamperPinsPrechargeDuration(uint32_t RTC_TamperPrechargeDuration);
void RTC_TimeStampOnTamperDetectionCmd(FunctionalState NewState);
void RTC_TamperPullUpCmd(FunctionalState NewState);

 
void RTC_WriteBackupRegister(uint32_t RTC_BKP_DR, uint32_t Data);
uint32_t RTC_ReadBackupRegister(uint32_t RTC_BKP_DR);


 
void RTC_TamperPinSelection(uint32_t RTC_TamperPin);
void RTC_TimeStampPinSelection(uint32_t RTC_TimeStampPin);
void RTC_OutputTypeConfig(uint32_t RTC_OutputType);

 
ErrorStatus RTC_SynchroShiftConfig(uint32_t RTC_ShiftAdd1S, uint32_t RTC_ShiftSubFS);

 
void RTC_ITConfig(uint32_t RTC_IT, FunctionalState NewState);
FlagStatus RTC_GetFlagStatus(uint32_t RTC_FLAG);
void RTC_ClearFlag(uint32_t RTC_FLAG);
ITStatus RTC_GetITStatus(uint32_t RTC_IT);
void RTC_ClearITPendingBit(uint32_t RTC_IT);









  



  

 
#line 53 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_sdio.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_sdio.h"



 



 

 

typedef struct
{
  uint32_t SDIO_ClockEdge;            
 

  uint32_t SDIO_ClockBypass;          

 

  uint32_t SDIO_ClockPowerSave;       

 

  uint32_t SDIO_BusWide;              
 

  uint32_t SDIO_HardwareFlowControl;  
 

  uint8_t SDIO_ClockDiv;              
 
                                           
} SDIO_InitTypeDef;

typedef struct
{
  uint32_t SDIO_Argument;  


 

  uint32_t SDIO_CmdIndex;   

  uint32_t SDIO_Response;  
 

  uint32_t SDIO_Wait;      
 

  uint32_t SDIO_CPSM;      

 
} SDIO_CmdInitTypeDef;

typedef struct
{
  uint32_t SDIO_DataTimeOut;     

  uint32_t SDIO_DataLength;      
 
  uint32_t SDIO_DataBlockSize;  
 
 
  uint32_t SDIO_TransferDir;    

 
 
  uint32_t SDIO_TransferMode;   
 
 
  uint32_t SDIO_DPSM;           

 
} SDIO_DataInitTypeDef;


 



 



 







 



 







  



 







 



 









 



 







 



 






  




 

#line 225 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_sdio.h"


  



 




 



 

#line 248 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_sdio.h"


 



 








 



 






  



 

#line 286 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_sdio.h"


 



 




 



 

#line 333 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_sdio.h"


 



 







 



 







 



 






 



 

#line 424 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_sdio.h"



#line 451 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_sdio.h"





 



 







 



 

 
 
 
void SDIO_DeInit(void);

 
void SDIO_Init(SDIO_InitTypeDef* SDIO_InitStruct);
void SDIO_StructInit(SDIO_InitTypeDef* SDIO_InitStruct);
void SDIO_ClockCmd(FunctionalState NewState);
void SDIO_SetPowerState(uint32_t SDIO_PowerState);
uint32_t SDIO_GetPowerState(void);

 
void SDIO_SendCommand(SDIO_CmdInitTypeDef *SDIO_CmdInitStruct);
void SDIO_CmdStructInit(SDIO_CmdInitTypeDef* SDIO_CmdInitStruct);
uint8_t SDIO_GetCommandResponse(void);
uint32_t SDIO_GetResponse(uint32_t SDIO_RESP);

 
void SDIO_DataConfig(SDIO_DataInitTypeDef* SDIO_DataInitStruct);
void SDIO_DataStructInit(SDIO_DataInitTypeDef* SDIO_DataInitStruct);
uint32_t SDIO_GetDataCounter(void);
uint32_t SDIO_ReadData(void);
void SDIO_WriteData(uint32_t Data);
uint32_t SDIO_GetFIFOCount(void);

 
void SDIO_StartSDIOReadWait(FunctionalState NewState);
void SDIO_StopSDIOReadWait(FunctionalState NewState);
void SDIO_SetSDIOReadWaitMode(uint32_t SDIO_ReadWaitMode);
void SDIO_SetSDIOOperation(FunctionalState NewState);
void SDIO_SendSDIOSuspendCmd(FunctionalState NewState);

 
void SDIO_CommandCompletionCmd(FunctionalState NewState);
void SDIO_CEATAITCmd(FunctionalState NewState);
void SDIO_SendCEATACmd(FunctionalState NewState);

 
void SDIO_DMACmd(FunctionalState NewState);

 
void SDIO_ITConfig(uint32_t SDIO_IT, FunctionalState NewState);
FlagStatus SDIO_GetFlagStatus(uint32_t SDIO_FLAG);
void SDIO_ClearFlag(uint32_t SDIO_FLAG);
ITStatus SDIO_GetITStatus(uint32_t SDIO_IT);
void SDIO_ClearITPendingBit(uint32_t SDIO_IT);









 



 

 
#line 54 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"


























  

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"



 



  

 



 

typedef struct
{
  uint16_t SPI_Direction;           
 

  uint16_t SPI_Mode;                
 

  uint16_t SPI_DataSize;            
 

  uint16_t SPI_CPOL;                
 

  uint16_t SPI_CPHA;                
 

  uint16_t SPI_NSS;                 

 
 
  uint16_t SPI_BaudRatePrescaler;   



 

  uint16_t SPI_FirstBit;            
 

  uint16_t SPI_CRCPolynomial;        
}SPI_InitTypeDef;



 

typedef struct
{

  uint16_t I2S_Mode;         
 

  uint16_t I2S_Standard;     
 

  uint16_t I2S_DataFormat;   
 

  uint16_t I2S_MCLKOutput;   
 

  uint32_t I2S_AudioFreq;    
 

  uint16_t I2S_CPOL;         
 
}I2S_InitTypeDef;

 



 

























 
  
#line 153 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"


 



 







 



 







  



 







 



 







 



 







  



 

#line 237 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"


  



 







 



 

#line 265 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"


 
  



 

#line 284 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"


 
  


 

#line 300 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"


 



 







 



 

#line 330 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"






 
            


 







 



 






 



 







 



 






 



 







 



 























 



 

#line 437 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"

#line 444 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"


 



 




 



 

#line 480 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_spi.h"


 
  


 

 
  

  
void SPI_I2S_DeInit(SPI_TypeDef* SPIx);

 
void SPI_Init(SPI_TypeDef* SPIx, SPI_InitTypeDef* SPI_InitStruct);
void I2S_Init(SPI_TypeDef* SPIx, I2S_InitTypeDef* I2S_InitStruct);
void SPI_StructInit(SPI_InitTypeDef* SPI_InitStruct);
void I2S_StructInit(I2S_InitTypeDef* I2S_InitStruct);
void SPI_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState);
void I2S_Cmd(SPI_TypeDef* SPIx, FunctionalState NewState);
void SPI_DataSizeConfig(SPI_TypeDef* SPIx, uint16_t SPI_DataSize);
void SPI_BiDirectionalLineConfig(SPI_TypeDef* SPIx, uint16_t SPI_Direction);
void SPI_NSSInternalSoftwareConfig(SPI_TypeDef* SPIx, uint16_t SPI_NSSInternalSoft);
void SPI_SSOutputCmd(SPI_TypeDef* SPIx, FunctionalState NewState);
void SPI_TIModeCmd(SPI_TypeDef* SPIx, FunctionalState NewState);

void I2S_FullDuplexConfig(SPI_TypeDef* I2Sxext, I2S_InitTypeDef* I2S_InitStruct);

  
void SPI_I2S_SendData(SPI_TypeDef* SPIx, uint16_t Data);
uint16_t SPI_I2S_ReceiveData(SPI_TypeDef* SPIx);

 
void SPI_CalculateCRC(SPI_TypeDef* SPIx, FunctionalState NewState);
void SPI_TransmitCRC(SPI_TypeDef* SPIx);
uint16_t SPI_GetCRC(SPI_TypeDef* SPIx, uint8_t SPI_CRC);
uint16_t SPI_GetCRCPolynomial(SPI_TypeDef* SPIx);

 
void SPI_I2S_DMACmd(SPI_TypeDef* SPIx, uint16_t SPI_I2S_DMAReq, FunctionalState NewState);

 
void SPI_I2S_ITConfig(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT, FunctionalState NewState);
FlagStatus SPI_I2S_GetFlagStatus(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG);
void SPI_I2S_ClearFlag(SPI_TypeDef* SPIx, uint16_t SPI_I2S_FLAG);
ITStatus SPI_I2S_GetITStatus(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT);
void SPI_I2S_ClearITPendingBit(SPI_TypeDef* SPIx, uint8_t SPI_I2S_IT);









 



 

 
#line 55 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_syscfg.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_syscfg.h"



 



  

 
 
  


  



  
#line 67 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_syscfg.h"
                                      
#line 77 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_syscfg.h"


  




  
#line 117 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_syscfg.h"


  




  




   






  




  







  



  

 
  
 
void SYSCFG_DeInit(void);
void SYSCFG_MemoryRemapConfig(uint8_t SYSCFG_MemoryRemap);
void SYSCFG_EXTILineConfig(uint8_t EXTI_PortSourceGPIOx, uint8_t EXTI_PinSourcex);
void SYSCFG_ETH_MediaInterfaceConfig(uint32_t SYSCFG_ETH_MediaInterface); 
void SYSCFG_CompensationCellCmd(FunctionalState NewState); 
FlagStatus SYSCFG_GetCompensationCellStatus(void);









  



  

 
#line 56 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"



 



  

 




 

typedef struct
{
  uint16_t TIM_Prescaler;         
 

  uint16_t TIM_CounterMode;       
 

  uint32_t TIM_Period;            

  

  uint16_t TIM_ClockDivision;     
 

  uint8_t TIM_RepetitionCounter;  






 
} TIM_TimeBaseInitTypeDef; 



 

typedef struct
{
  uint16_t TIM_OCMode;        
 

  uint16_t TIM_OutputState;   
 

  uint16_t TIM_OutputNState;  

 

  uint32_t TIM_Pulse;         
 

  uint16_t TIM_OCPolarity;    
 

  uint16_t TIM_OCNPolarity;   

 

  uint16_t TIM_OCIdleState;   

 

  uint16_t TIM_OCNIdleState;  

 
} TIM_OCInitTypeDef;



 

typedef struct
{

  uint16_t TIM_Channel;      
 

  uint16_t TIM_ICPolarity;   
 

  uint16_t TIM_ICSelection;  
 

  uint16_t TIM_ICPrescaler;  
 

  uint16_t TIM_ICFilter;     
 
} TIM_ICInitTypeDef;




 

typedef struct
{

  uint16_t TIM_OSSRState;        
 

  uint16_t TIM_OSSIState;        
 

  uint16_t TIM_LOCKLevel;        
  

  uint16_t TIM_DeadTime;         

 

  uint16_t TIM_Break;            
 

  uint16_t TIM_BreakPolarity;    
 

  uint16_t TIM_AutomaticOutput;  
 
} TIM_BDTRInitTypeDef;

 



 

#line 189 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"
                                          
#line 202 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"
                                     
 
#line 212 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"
 
#line 219 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"
 


 
#line 231 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"
                                






 

#line 260 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


 



 







  



 





                                 




                                 







  



 

#line 309 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


 



 

#line 327 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 







 



 
  






 



 







  



 







  



 







  



 







  



 







  



 







  



 







  



 

#line 451 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 







 



 







  



 







  



 







  



 

#line 513 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 

#line 529 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 

#line 545 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 

#line 562 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"

#line 571 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 

#line 619 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 

#line 663 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 

#line 679 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"



  



 

#line 696 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 

#line 724 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 







  



  






 



 







  



 







  



 

#line 785 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  




 

#line 803 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"
  


  



 

#line 818 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 







  



 





                                     


  



 







  



 

#line 879 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 

#line 895 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


  



 







  


 














#line 937 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"



  


 

#line 969 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"



  



 




  



 




  



 

#line 1014 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_tim.h"


 



 

 
  

 
void TIM_DeInit(TIM_TypeDef* TIMx);
void TIM_TimeBaseInit(TIM_TypeDef* TIMx, TIM_TimeBaseInitTypeDef* TIM_TimeBaseInitStruct);
void TIM_TimeBaseStructInit(TIM_TimeBaseInitTypeDef* TIM_TimeBaseInitStruct);
void TIM_PrescalerConfig(TIM_TypeDef* TIMx, uint16_t Prescaler, uint16_t TIM_PSCReloadMode);
void TIM_CounterModeConfig(TIM_TypeDef* TIMx, uint16_t TIM_CounterMode);
void TIM_SetCounter(TIM_TypeDef* TIMx, uint32_t Counter);
void TIM_SetAutoreload(TIM_TypeDef* TIMx, uint32_t Autoreload);
uint32_t TIM_GetCounter(TIM_TypeDef* TIMx);
uint16_t TIM_GetPrescaler(TIM_TypeDef* TIMx);
void TIM_UpdateDisableConfig(TIM_TypeDef* TIMx, FunctionalState NewState);
void TIM_UpdateRequestConfig(TIM_TypeDef* TIMx, uint16_t TIM_UpdateSource);
void TIM_ARRPreloadConfig(TIM_TypeDef* TIMx, FunctionalState NewState);
void TIM_SelectOnePulseMode(TIM_TypeDef* TIMx, uint16_t TIM_OPMode);
void TIM_SetClockDivision(TIM_TypeDef* TIMx, uint16_t TIM_CKD);
void TIM_Cmd(TIM_TypeDef* TIMx, FunctionalState NewState);

 
void TIM_OC1Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);
void TIM_OC2Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);
void TIM_OC3Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);
void TIM_OC4Init(TIM_TypeDef* TIMx, TIM_OCInitTypeDef* TIM_OCInitStruct);
void TIM_OCStructInit(TIM_OCInitTypeDef* TIM_OCInitStruct);
void TIM_SelectOCxM(TIM_TypeDef* TIMx, uint16_t TIM_Channel, uint16_t TIM_OCMode);
void TIM_SetCompare1(TIM_TypeDef* TIMx, uint32_t Compare1);
void TIM_SetCompare2(TIM_TypeDef* TIMx, uint32_t Compare2);
void TIM_SetCompare3(TIM_TypeDef* TIMx, uint32_t Compare3);
void TIM_SetCompare4(TIM_TypeDef* TIMx, uint32_t Compare4);
void TIM_ForcedOC1Config(TIM_TypeDef* TIMx, uint16_t TIM_ForcedAction);
void TIM_ForcedOC2Config(TIM_TypeDef* TIMx, uint16_t TIM_ForcedAction);
void TIM_ForcedOC3Config(TIM_TypeDef* TIMx, uint16_t TIM_ForcedAction);
void TIM_ForcedOC4Config(TIM_TypeDef* TIMx, uint16_t TIM_ForcedAction);
void TIM_OC1PreloadConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);
void TIM_OC2PreloadConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);
void TIM_OC3PreloadConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);
void TIM_OC4PreloadConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPreload);
void TIM_OC1FastConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCFast);
void TIM_OC2FastConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCFast);
void TIM_OC3FastConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCFast);
void TIM_OC4FastConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCFast);
void TIM_ClearOC1Ref(TIM_TypeDef* TIMx, uint16_t TIM_OCClear);
void TIM_ClearOC2Ref(TIM_TypeDef* TIMx, uint16_t TIM_OCClear);
void TIM_ClearOC3Ref(TIM_TypeDef* TIMx, uint16_t TIM_OCClear);
void TIM_ClearOC4Ref(TIM_TypeDef* TIMx, uint16_t TIM_OCClear);
void TIM_OC1PolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPolarity);
void TIM_OC1NPolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCNPolarity);
void TIM_OC2PolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPolarity);
void TIM_OC2NPolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCNPolarity);
void TIM_OC3PolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPolarity);
void TIM_OC3NPolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCNPolarity);
void TIM_OC4PolarityConfig(TIM_TypeDef* TIMx, uint16_t TIM_OCPolarity);
void TIM_CCxCmd(TIM_TypeDef* TIMx, uint16_t TIM_Channel, uint16_t TIM_CCx);
void TIM_CCxNCmd(TIM_TypeDef* TIMx, uint16_t TIM_Channel, uint16_t TIM_CCxN);

 
void TIM_ICInit(TIM_TypeDef* TIMx, TIM_ICInitTypeDef* TIM_ICInitStruct);
void TIM_ICStructInit(TIM_ICInitTypeDef* TIM_ICInitStruct);
void TIM_PWMIConfig(TIM_TypeDef* TIMx, TIM_ICInitTypeDef* TIM_ICInitStruct);
uint32_t TIM_GetCapture1(TIM_TypeDef* TIMx);
uint32_t TIM_GetCapture2(TIM_TypeDef* TIMx);
uint32_t TIM_GetCapture3(TIM_TypeDef* TIMx);
uint32_t TIM_GetCapture4(TIM_TypeDef* TIMx);
void TIM_SetIC1Prescaler(TIM_TypeDef* TIMx, uint16_t TIM_ICPSC);
void TIM_SetIC2Prescaler(TIM_TypeDef* TIMx, uint16_t TIM_ICPSC);
void TIM_SetIC3Prescaler(TIM_TypeDef* TIMx, uint16_t TIM_ICPSC);
void TIM_SetIC4Prescaler(TIM_TypeDef* TIMx, uint16_t TIM_ICPSC);

 
void TIM_BDTRConfig(TIM_TypeDef* TIMx, TIM_BDTRInitTypeDef *TIM_BDTRInitStruct);
void TIM_BDTRStructInit(TIM_BDTRInitTypeDef* TIM_BDTRInitStruct);
void TIM_CtrlPWMOutputs(TIM_TypeDef* TIMx, FunctionalState NewState);
void TIM_SelectCOM(TIM_TypeDef* TIMx, FunctionalState NewState);
void TIM_CCPreloadControl(TIM_TypeDef* TIMx, FunctionalState NewState);

 
void TIM_ITConfig(TIM_TypeDef* TIMx, uint16_t TIM_IT, FunctionalState NewState);
void TIM_GenerateEvent(TIM_TypeDef* TIMx, uint16_t TIM_EventSource);
FlagStatus TIM_GetFlagStatus(TIM_TypeDef* TIMx, uint16_t TIM_FLAG);
void TIM_ClearFlag(TIM_TypeDef* TIMx, uint16_t TIM_FLAG);
ITStatus TIM_GetITStatus(TIM_TypeDef* TIMx, uint16_t TIM_IT);
void TIM_ClearITPendingBit(TIM_TypeDef* TIMx, uint16_t TIM_IT);
void TIM_DMAConfig(TIM_TypeDef* TIMx, uint16_t TIM_DMABase, uint16_t TIM_DMABurstLength);
void TIM_DMACmd(TIM_TypeDef* TIMx, uint16_t TIM_DMASource, FunctionalState NewState);
void TIM_SelectCCDMA(TIM_TypeDef* TIMx, FunctionalState NewState);

 
void TIM_InternalClockConfig(TIM_TypeDef* TIMx);
void TIM_ITRxExternalClockConfig(TIM_TypeDef* TIMx, uint16_t TIM_InputTriggerSource);
void TIM_TIxExternalClockConfig(TIM_TypeDef* TIMx, uint16_t TIM_TIxExternalCLKSource,
                                uint16_t TIM_ICPolarity, uint16_t ICFilter);
void TIM_ETRClockMode1Config(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler, uint16_t TIM_ExtTRGPolarity,
                             uint16_t ExtTRGFilter);
void TIM_ETRClockMode2Config(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler, 
                             uint16_t TIM_ExtTRGPolarity, uint16_t ExtTRGFilter);

 
void TIM_SelectInputTrigger(TIM_TypeDef* TIMx, uint16_t TIM_InputTriggerSource);
void TIM_SelectOutputTrigger(TIM_TypeDef* TIMx, uint16_t TIM_TRGOSource);
void TIM_SelectSlaveMode(TIM_TypeDef* TIMx, uint16_t TIM_SlaveMode);
void TIM_SelectMasterSlaveMode(TIM_TypeDef* TIMx, uint16_t TIM_MasterSlaveMode);
void TIM_ETRConfig(TIM_TypeDef* TIMx, uint16_t TIM_ExtTRGPrescaler, uint16_t TIM_ExtTRGPolarity,
                   uint16_t ExtTRGFilter);

    
void TIM_EncoderInterfaceConfig(TIM_TypeDef* TIMx, uint16_t TIM_EncoderMode,
                                uint16_t TIM_IC1Polarity, uint16_t TIM_IC2Polarity);
void TIM_SelectHallSensor(TIM_TypeDef* TIMx, FunctionalState NewState);

 
void TIM_RemapConfig(TIM_TypeDef* TIMx, uint16_t TIM_Remap);









  



 

 
#line 57 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"


























  

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"



 



  

  



  
  
typedef struct
{
  uint32_t USART_BaudRate;            



 

  uint16_t USART_WordLength;          
 

  uint16_t USART_StopBits;            
 

  uint16_t USART_Parity;              




 
 
  uint16_t USART_Mode;                
 

  uint16_t USART_HardwareFlowControl; 

 
} USART_InitTypeDef;



  
  
typedef struct
{

  uint16_t USART_Clock;   
 

  uint16_t USART_CPOL;    
 

  uint16_t USART_CPHA;    
 

  uint16_t USART_LastBit; 

 
} USART_ClockInitTypeDef;

 



  
  
#line 116 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"








  
  


                                    




  



  
  
#line 147 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"


  



  
  
#line 161 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"


  



  
  





  



  
#line 188 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"


  



  






  



 
  






  



 







 



 







  



 
  
#line 255 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"



 



 

#line 276 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"


 



 







  



 







 



 
  







 



 







  



 

#line 348 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_usart.h"
                              








  



  

 
   

  
void USART_DeInit(USART_TypeDef* USARTx);

 
void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct);
void USART_StructInit(USART_InitTypeDef* USART_InitStruct);
void USART_ClockInit(USART_TypeDef* USARTx, USART_ClockInitTypeDef* USART_ClockInitStruct);
void USART_ClockStructInit(USART_ClockInitTypeDef* USART_ClockInitStruct);
void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_SetPrescaler(USART_TypeDef* USARTx, uint8_t USART_Prescaler);
void USART_OverSampling8Cmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_OneBitMethodCmd(USART_TypeDef* USARTx, FunctionalState NewState);

  
void USART_SendData(USART_TypeDef* USARTx, uint16_t Data);
uint16_t USART_ReceiveData(USART_TypeDef* USARTx);

 
void USART_SetAddress(USART_TypeDef* USARTx, uint8_t USART_Address);
void USART_WakeUpConfig(USART_TypeDef* USARTx, uint16_t USART_WakeUp);
void USART_ReceiverWakeUpCmd(USART_TypeDef* USARTx, FunctionalState NewState);

 
void USART_LINBreakDetectLengthConfig(USART_TypeDef* USARTx, uint16_t USART_LINBreakDetectLength);
void USART_LINCmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_SendBreak(USART_TypeDef* USARTx);

 
void USART_HalfDuplexCmd(USART_TypeDef* USARTx, FunctionalState NewState);

 
void USART_SmartCardCmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_SmartCardNACKCmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_SetGuardTime(USART_TypeDef* USARTx, uint8_t USART_GuardTime);

 
void USART_IrDAConfig(USART_TypeDef* USARTx, uint16_t USART_IrDAMode);
void USART_IrDACmd(USART_TypeDef* USARTx, FunctionalState NewState);

 
void USART_DMACmd(USART_TypeDef* USARTx, uint16_t USART_DMAReq, FunctionalState NewState);

 
void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState);
FlagStatus USART_GetFlagStatus(USART_TypeDef* USARTx, uint16_t USART_FLAG);
void USART_ClearFlag(USART_TypeDef* USARTx, uint16_t USART_FLAG);
ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT);
void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT);









  



  

 
#line 58 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_wwdg.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_wwdg.h"



 



  

 
 



  
  


 
  
#line 69 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_wwdg.h"



  



  

 
 
  
   
void WWDG_DeInit(void);

 
void WWDG_SetPrescaler(uint32_t WWDG_Prescaler);
void WWDG_SetWindowValue(uint8_t WindowValue);
void WWDG_EnableIT(void);
void WWDG_SetCounter(uint8_t Counter);

 
void WWDG_Enable(uint8_t Counter);

 
FlagStatus WWDG_GetFlagStatus(void);
void WWDG_ClearFlag(void);









  



  

 
#line 59 "..\\52_STM32F4_System\\stm32f4xx_conf.h"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\misc.h"


























 

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\misc.h"



 



 

 



 

typedef struct
{
  uint8_t NVIC_IRQChannel;                    


 

  uint8_t NVIC_IRQChannelPreemptionPriority;  


 

  uint8_t NVIC_IRQChannelSubPriority;         


 

  FunctionalState NVIC_IRQChannelCmd;         

    
} NVIC_InitTypeDef;
 
 



 



 








 



 

#line 105 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\misc.h"


 



 

#line 123 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\misc.h"















 



 







 



 

 
 

void NVIC_PriorityGroupConfig(uint32_t NVIC_PriorityGroup);
void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct);
void NVIC_SetVectorTable(uint32_t NVIC_VectTab, uint32_t Offset);
void NVIC_SystemLPConfig(uint8_t LowPowerMode, FunctionalState NewState);
void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource);









 



 

 
#line 60 "..\\52_STM32F4_System\\stm32f4xx_conf.h"

 
 



 
   



 
 

 
#line 91 "..\\52_STM32F4_System\\stm32f4xx_conf.h"



 
#line 6990 "..\\52_STM32F4_System\\stm32f4xx.h"




 

















 









 

  

 

 
#line 5 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 6 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdio.h"
 
 
 





 






 













#line 38 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdio.h"


  
  typedef unsigned int size_t;    








 
 

 
  typedef struct __va_list __va_list;





   




 




typedef struct __fpos_t_struct {
    unsigned __int64 __pos;
    



 
    struct {
        unsigned int __state1, __state2;
    } __mbstate;
} fpos_t;
   


 


   

 

typedef struct __FILE FILE;
   






 

extern FILE __stdin, __stdout, __stderr;
extern FILE *__aeabi_stdin, *__aeabi_stdout, *__aeabi_stderr;

#line 129 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdio.h"
    

    

    





     



   


 


   


 

   



 

   


 




   


 





    


 






extern __declspec(__nothrow) int remove(const char *  ) __attribute__((__nonnull__(1)));
   





 
extern __declspec(__nothrow) int rename(const char *  , const char *  ) __attribute__((__nonnull__(1,2)));
   








 
extern __declspec(__nothrow) FILE *tmpfile(void);
   




 
extern __declspec(__nothrow) char *tmpnam(char *  );
   











 

extern __declspec(__nothrow) int fclose(FILE *  ) __attribute__((__nonnull__(1)));
   







 
extern __declspec(__nothrow) int fflush(FILE *  );
   







 
extern __declspec(__nothrow) FILE *fopen(const char * __restrict  ,
                           const char * __restrict  ) __attribute__((__nonnull__(1,2)));
   








































 
extern __declspec(__nothrow) FILE *freopen(const char * __restrict  ,
                    const char * __restrict  ,
                    FILE * __restrict  ) __attribute__((__nonnull__(2,3)));
   








 
extern __declspec(__nothrow) void setbuf(FILE * __restrict  ,
                    char * __restrict  ) __attribute__((__nonnull__(1)));
   




 
extern __declspec(__nothrow) int setvbuf(FILE * __restrict  ,
                   char * __restrict  ,
                   int  , size_t  ) __attribute__((__nonnull__(1)));
   















 
#pragma __printf_args
extern __declspec(__nothrow) int fprintf(FILE * __restrict  ,
                    const char * __restrict  , ...) __attribute__((__nonnull__(1,2)));
   


















 
#pragma __printf_args
extern __declspec(__nothrow) int _fprintf(FILE * __restrict  ,
                     const char * __restrict  , ...) __attribute__((__nonnull__(1,2)));
   



 
#pragma __printf_args
extern __declspec(__nothrow) int printf(const char * __restrict  , ...) __attribute__((__nonnull__(1)));
   




 
#pragma __printf_args
extern __declspec(__nothrow) int _printf(const char * __restrict  , ...) __attribute__((__nonnull__(1)));
   



 
#pragma __printf_args
extern __declspec(__nothrow) int sprintf(char * __restrict  , const char * __restrict  , ...) __attribute__((__nonnull__(1,2)));
   






 
#pragma __printf_args
extern __declspec(__nothrow) int _sprintf(char * __restrict  , const char * __restrict  , ...) __attribute__((__nonnull__(1,2)));
   



 

#pragma __printf_args
extern __declspec(__nothrow) int snprintf(char * __restrict  , size_t  ,
                     const char * __restrict  , ...) __attribute__((__nonnull__(3)));
   















 

#pragma __printf_args
extern __declspec(__nothrow) int _snprintf(char * __restrict  , size_t  ,
                      const char * __restrict  , ...) __attribute__((__nonnull__(3)));
   



 
#pragma __scanf_args
extern __declspec(__nothrow) int fscanf(FILE * __restrict  ,
                    const char * __restrict  , ...) __attribute__((__nonnull__(1,2)));
   






























 
#pragma __scanf_args
extern __declspec(__nothrow) int _fscanf(FILE * __restrict  ,
                     const char * __restrict  , ...) __attribute__((__nonnull__(1,2)));
   



 
#pragma __scanf_args
extern __declspec(__nothrow) int scanf(const char * __restrict  , ...) __attribute__((__nonnull__(1)));
   






 
#pragma __scanf_args
extern __declspec(__nothrow) int _scanf(const char * __restrict  , ...) __attribute__((__nonnull__(1)));
   



 
#pragma __scanf_args
extern __declspec(__nothrow) int sscanf(const char * __restrict  ,
                    const char * __restrict  , ...) __attribute__((__nonnull__(1,2)));
   








 
#pragma __scanf_args
extern __declspec(__nothrow) int _sscanf(const char * __restrict  ,
                     const char * __restrict  , ...) __attribute__((__nonnull__(1,2)));
   



 

 
extern __declspec(__nothrow) int vfscanf(FILE * __restrict  , const char * __restrict  , __va_list) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) int vscanf(const char * __restrict  , __va_list) __attribute__((__nonnull__(1)));
extern __declspec(__nothrow) int vsscanf(const char * __restrict  , const char * __restrict  , __va_list) __attribute__((__nonnull__(1,2)));

extern __declspec(__nothrow) int _vfscanf(FILE * __restrict  , const char * __restrict  , __va_list) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) int _vscanf(const char * __restrict  , __va_list) __attribute__((__nonnull__(1)));
extern __declspec(__nothrow) int _vsscanf(const char * __restrict  , const char * __restrict  , __va_list) __attribute__((__nonnull__(1,2)));

extern __declspec(__nothrow) int vprintf(const char * __restrict  , __va_list  ) __attribute__((__nonnull__(1)));
   





 
extern __declspec(__nothrow) int _vprintf(const char * __restrict  , __va_list  ) __attribute__((__nonnull__(1)));
   



 
extern __declspec(__nothrow) int vfprintf(FILE * __restrict  ,
                    const char * __restrict  , __va_list  ) __attribute__((__nonnull__(1,2)));
   






 
extern __declspec(__nothrow) int vsprintf(char * __restrict  ,
                     const char * __restrict  , __va_list  ) __attribute__((__nonnull__(1,2)));
   






 

extern __declspec(__nothrow) int vsnprintf(char * __restrict  , size_t  ,
                     const char * __restrict  , __va_list  ) __attribute__((__nonnull__(3)));
   







 

extern __declspec(__nothrow) int _vsprintf(char * __restrict  ,
                      const char * __restrict  , __va_list  ) __attribute__((__nonnull__(1,2)));
   



 
extern __declspec(__nothrow) int _vfprintf(FILE * __restrict  ,
                     const char * __restrict  , __va_list  ) __attribute__((__nonnull__(1,2)));
   



 
extern __declspec(__nothrow) int _vsnprintf(char * __restrict  , size_t  ,
                      const char * __restrict  , __va_list  ) __attribute__((__nonnull__(3)));
   



 
extern __declspec(__nothrow) int fgetc(FILE *  ) __attribute__((__nonnull__(1)));
   







 
extern __declspec(__nothrow) char *fgets(char * __restrict  , int  ,
                    FILE * __restrict  ) __attribute__((__nonnull__(1,3)));
   










 
extern __declspec(__nothrow) int fputc(int  , FILE *  ) __attribute__((__nonnull__(2)));
   







 
extern __declspec(__nothrow) int fputs(const char * __restrict  , FILE * __restrict  ) __attribute__((__nonnull__(1,2)));
   




 
extern __declspec(__nothrow) int getc(FILE *  ) __attribute__((__nonnull__(1)));
   







 




    extern __declspec(__nothrow) int (getchar)(void);

   





 
extern __declspec(__nothrow) char *gets(char *  ) __attribute__((__nonnull__(1)));
   









 
extern __declspec(__nothrow) int putc(int  , FILE *  ) __attribute__((__nonnull__(2)));
   





 




    extern __declspec(__nothrow) int (putchar)(int  );

   



 
extern __declspec(__nothrow) int puts(const char *  ) __attribute__((__nonnull__(1)));
   





 
extern __declspec(__nothrow) int ungetc(int  , FILE *  ) __attribute__((__nonnull__(2)));
   






















 

extern __declspec(__nothrow) size_t fread(void * __restrict  ,
                    size_t  , size_t  , FILE * __restrict  ) __attribute__((__nonnull__(1,4)));
   











 

extern __declspec(__nothrow) size_t __fread_bytes_avail(void * __restrict  ,
                    size_t  , FILE * __restrict  ) __attribute__((__nonnull__(1,3)));
   











 

extern __declspec(__nothrow) size_t fwrite(const void * __restrict  ,
                    size_t  , size_t  , FILE * __restrict  ) __attribute__((__nonnull__(1,4)));
   







 

extern __declspec(__nothrow) int fgetpos(FILE * __restrict  , fpos_t * __restrict  ) __attribute__((__nonnull__(1,2)));
   








 
extern __declspec(__nothrow) int fseek(FILE *  , long int  , int  ) __attribute__((__nonnull__(1)));
   














 
extern __declspec(__nothrow) int fsetpos(FILE * __restrict  , const fpos_t * __restrict  ) __attribute__((__nonnull__(1,2)));
   










 
extern __declspec(__nothrow) long int ftell(FILE *  ) __attribute__((__nonnull__(1)));
   











 
extern __declspec(__nothrow) void rewind(FILE *  ) __attribute__((__nonnull__(1)));
   





 

extern __declspec(__nothrow) void clearerr(FILE *  ) __attribute__((__nonnull__(1)));
   




 

extern __declspec(__nothrow) int feof(FILE *  ) __attribute__((__nonnull__(1)));
   


 
extern __declspec(__nothrow) int ferror(FILE *  ) __attribute__((__nonnull__(1)));
   


 
extern __declspec(__nothrow) void perror(const char *  );
   









 

extern __declspec(__nothrow) int _fisatty(FILE *   ) __attribute__((__nonnull__(1)));
    
 

extern __declspec(__nothrow) void __use_no_semihosting_swi(void);
extern __declspec(__nothrow) void __use_no_semihosting(void);
    





 











#line 948 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdio.h"



 

#line 7 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\23_FUNC_Para\\ParaProcess.h"



#line 5 "..\\23_FUNC_Para\\ParaProcess.h"
extern u16 DefaultParaTableNum;

struct	ATTR_BITS	{
u16 WREN:1;			
u16 RUNWREN:1;			

u16 SIGN:1;			
u16 rsvd1:12;			
};

union	ATTR	{
struct	ATTR_BITS	bit;		
u16 all;
};

struct	SysPara	{
u16		DATA;		
union	ATTR		ATTR;		
u16		UPLIMIT;	
u16		LOWLIMIT;	
};

typedef struct	DefaultSysPara	{
    u16     ParaID;     
    u16		DATA;		
    union	ATTR		ATTR;		
    u16		UPLIMIT;	
    u16		LOWLIMIT;	
}DefaultSysParaType;
typedef struct	DefectConfig{
	u16 DefectBit;
	u16 EnID;     
	u16 DefModeID;
	u16 EnDlyID;  
	u16 RstDlyID; 
	u16 RstTypID; 
	u16 EnTrigID; 
	u16  SafeID;  
	u16 CountEN;  
	u16 CountRST;  
	u16 DefectStateTemp;
	u16 DefectState;    
}DefectConfigType;

void DownLoadToDsp_Judge (u16 PARAID);
void DefectProcess(u64 in,DefectConfigType *DefectTable  );
void DefectParaProcess(DefectConfigType *DefectTable  );
extern void	CalculPara1(void);
unsigned int CRC16ForSingle(unsigned int Data); 
void CRC16ForSingleReset(void);


#line 8 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\41_COMM_Modbus\\ExterUart.H"
#line 4 "..\\41_COMM_Modbus\\ExterUart.H"













struct	EXUART_COMMAND_BIT{
u16 PARAID:14;			
u16 CONTENT:1;			
u16 RWBIT:1;			
};
union	EXUART_COMMAND{
u16 all;
struct	EXUART_COMMAND_BIT	bit;
};

extern u8 AdjModFlag; 
extern u8 LoadDefaultParaFlag; 
extern u8 DSPReturnPCFlag; 

extern void Mdb_Rx_data(void);
extern void Mdb_Tx_data(void);

#line 9 "..\\23_FUNC_Para\\ExternPrototype.h"

#line 1 "..\\15_FUNC_DIDO\\IO.h"



#line 5 "..\\15_FUNC_DIDO\\IO.h"






 





 




 





 




 




 




 




 





 





 




 




 





 





 





 





 





 





 





 





 





 




struct	IO_IN_BIT
{
	u16 IN0:1;	
	u16 IN1:1;	
	u16 IN2:1;	
	u16 IN3:1;	
	u16 IN4:1;	
	u16 IN5:1;	
	u16 IN6:1;	
	u16 IN7:1;	
};
union	IO_IN{
unsigned int all;
struct	IO_IN_BIT	bit;
};

struct	DI_BIT
{
	u16 DI00	:1;
	u16 DI01	:1;
	u16 DI02	:1;
	u16 DI03	:1;
	u16 DI04	:1;
	u16 DI05	:1;
	u16 DI06	:1;
	u16 DI07	:1;
	u16 DI08	:1;
	u16 DI09	:1;
	u16 DI10	:1;
	u16 DI11	:1;
	u16 DI12	:1;
	u16 DI13	:1;
	u16 DI14	:1;
	u16 DI15	:1;
	u16 DI16	:1;
	u16 DI17	:1;
	u16 DI18	:1;
	u16 DI19	:1;
	u16 DI20	:1;
	u16 DI21	:1;
	u16 DI22	:1;
	u16 DI23	:1;
	u16 DI24	:1;
	u16 DI25	:1;
	u16 DI26	:1;
	u16 DI27	:1;
	u16 DI28	:1;
	u16 DI29	:1;
	u16 DI30	:1;
	u16 DI31	:1;			
};
union	DI_STATUS
{
    u32 all;
    struct	DI_BIT	bit;
};

struct TONTOF_CNT
{
	u16 DI00;
	u16 DI01;
	u16 DI02;
	u16 DI03;
	u16 DI04;
	u16 DI05;
	u16 DI06;
	u16 DI07;
	u16 DI08;
	u16 DI09;
	u16 DI10;
	u16 DI11;
	u16 DI12;
	u16 DI13;
	u16 DI14;
	u16 DI15;
	u16 DI16;
	u16 DI17;
	u16 DI18;
	u16 DI19;
	u16 DI20;
	u16 DI21;
	u16 DI22;
	u16 DI23;
	u16 DI24;
	u16 DI25;
	u16 DI26;
	u16 DI27;
	u16 DI28;
	u16 DI29;
	u16 DI30;
	u16 DI31;
	u16 ENPO;
};

#line 231 "..\\15_FUNC_DIDO\\IO.h"

extern u16 MoutValue[33];     

extern _Bool OD0;	  
extern _Bool OD1;	  
extern _Bool OD2;	  
extern _Bool OD3;	  
extern _Bool OD4;	  
extern _Bool OD5;	  
extern _Bool OD6;	  
extern _Bool OD7;	  
extern _Bool OD8;	  
extern _Bool OD9;	  
extern _Bool OD10;	  
extern _Bool OD11;	  
extern _Bool OD12;	  
extern _Bool OD13;	  
extern _Bool OD14;	  
extern _Bool OD15;	  

extern _Bool SAFE;	 
extern _Bool BK;		  
extern _Bool BKOUT;		  
extern _Bool DefectCodeClear;
extern _Bool SafeRunErrFlag; 
extern _Bool StopRunErrFlag; 
extern _Bool NormRunErrFlag; 
extern _Bool SnStopErrFlag; 
extern _Bool OpenRunErrFlag; 


void PWR3_Configuration(void);
void GPIO_Configuration(void);
void GPIO_Configuration1(void);
_Bool TON_TOF(_Bool DIx, _Bool DIx_Old ,u16 *TonCnt, u16 *TofCnt, u16 TonFilter, u16 TofFilter);
void DI_DO_Pro(void);
void Fan0ErrCheck(void);
void Fan1ErrCheck(void);
void Mout(void);




#line 11 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\28_FUNC_TimeBase\\TaskScheduler.h"
#line 4 "..\\28_FUNC_TimeBase\\TaskScheduler.h"


typedef struct
{
    u8   TaskStartFlag;
    u16  TaskLoopTime;
    u16  TaskTimeCnt;
	void (*TaskHand)();
} USERTASK_TypeDef;		  			


struct	DEFECT_BITL
{
	unsigned int SERVOOVERLOAD:1;	
	unsigned int OVERVOL:1;			
	unsigned int LOWVOL:1;			
	unsigned int DOGRESETDSP:1;		
	unsigned int POSLOS:1;			
	unsigned int RESERVE5:1;		
	unsigned int IGBTGR2:1;			
	unsigned int IGBTGR1:1;			
	unsigned int MOTOOVERLOAD:1;	
	unsigned int FAULT:1;			
	unsigned int ERRSTOP:1;			
	unsigned int DLSK:1;			
	unsigned int EEPROMWRITEERR:1;	
	unsigned int EEPROMREADERR:1;	
	unsigned int SDSK:1;			
	unsigned int ARMCOMMERR:1;		
};

union	DEFECT_FLAGL{
unsigned int all;
struct	DEFECT_BITL	bit;
};


struct	DEFECT_BITH
{
	unsigned int RESERVE00:1;		
	unsigned int CANOPENERR:1;		
	unsigned int BKPOWERLOWVOL:1;	
	unsigned int POWER24VLOWVOL:1;	
	unsigned int RESERVE04:1;		
	unsigned int IGBTOVERTEMP11:1;	
	unsigned int MOTOOVERTEMP1:1;	
	unsigned int RESERVE07:1;		
	unsigned int CHARGECOMMERR:1;	
	unsigned int RESERVE09:1;      	
	unsigned int RESERVE10:1;		
	unsigned int DC24VOVERTEMP:1;   
	unsigned int FAN1ERR:1;    		
	unsigned int FAN0ERR:1;  		
	unsigned int RESERVE14:1;  		
	unsigned int RESERVE15:1;		
};

union	DEFECT_FLAGH{
unsigned int all;
struct	DEFECT_BITH	bit;
};


struct	DEFECT_BITM
{
	unsigned int RESERVE00:1;		
	unsigned int OVERPOSITION:1;	
	unsigned int FLASHVALIFYERR:1;	
	unsigned int RESERVE03:1;		
	unsigned int RESERVE04:1;		
	unsigned int RESERVE05:1;		
	unsigned int RESERVE06:1;		
	unsigned int RESERVE07:1;		
	unsigned int RESERVE08:1;		
	unsigned int RESERVE09:1;		
	unsigned int RESERVE10:1;		
	unsigned int RESERVE11:1;		
	unsigned int RESERVE12:1;		
	unsigned int RESERVE13:1;		
	unsigned int RESERVE14:1;		
	unsigned int RESERVE15:1;		
};

union	DEFECT_FLAGM{
unsigned int all;
struct	DEFECT_BITM	bit;
};

void AddUserTask(void (*pUserTask)(), u16 UesrTaskLoopTime, u8 UesrTaskPriority);
void UserTaskSchedule(void);
void UserTaskPrecess(void);
void ReadDefectCodeL(void);
void ReadDefectCodeH(void);
void ReadDefectCodeM(void);
void Task10ms(void);



#line 12 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\13_FUNC_ADC\\adc_config.h"
#line 4 "..\\13_FUNC_ADC\\adc_config.h"


























extern vu16 ADC_ConvValue[10];

void ADC_Configuration(void);




#line 13 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\14_FUNC_DAC\\dac_config.h"













 




 

#line 22 "..\\14_FUNC_DAC\\dac_config.h"



void DAC_Configuration(void);



 
#line 14 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\27_FUNC_PLCFunc\\PLCFunction.h"













 




 


#line 23 "..\\27_FUNC_PLCFunc\\PLCFunction.h"





typedef struct
{
    u8*  PLC_TON_TOF_Out;
    u8*  PLC_TON_TOF_In;
    u32  PLC_TON_TOF_Time;
	u32  PLC_TON_TOF_TimeCnt;
	u8   PLC_Type;
} PLC_TON_TOF_TypeDef;		  

typedef struct
{
    u8*  PLC_CLK_TRIG_Out;
    u8*  PLC_CLK_TRIG_In;
	u8   PLC_CLK_TRIG_InOld;
    u16  PLC_CLK_TRIG_TimeCnt;
	u8   PLC_CLK_TRIG_Type;
} PLC_CLK_TRIG_TypeDef;		  









 
void PLC_TON(u8* PLC_TONOut, u8* PLC_TONIn, u32 PLC_TON_Time);









 
void PLC_TOF(u8* PLC_TOFOut, u8* PLC_TOFIn, u32 PLC_TOF_Time);







 
void PLC_TON_TOF_Process(void);








 
void PLC_CLK_R_TRIG(u8* PLC_CLK_R_TRIG_Q, u8* PLC_CLK_TRIG_In);








 
void PLC_CLK_F_TRIG(u8* PLC_CLK_F_TRIG_Q, u8* PLC_CLK_TRIG_In);







 
void PLC_CLK_TRIG_Precoss(void);



 
#line 15 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\CANopen.h"






 





#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\applicfg.h"






 




#line 1 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\string.h"
 
 
 
 




 








 












#line 38 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\string.h"


  
  typedef unsigned int size_t;








extern __declspec(__nothrow) void *memcpy(void * __restrict  ,
                    const void * __restrict  , size_t  ) __attribute__((__nonnull__(1,2)));
   




 
extern __declspec(__nothrow) void *memmove(void *  ,
                    const void *  , size_t  ) __attribute__((__nonnull__(1,2)));
   







 
extern __declspec(__nothrow) char *strcpy(char * __restrict  , const char * __restrict  ) __attribute__((__nonnull__(1,2)));
   




 
extern __declspec(__nothrow) char *strncpy(char * __restrict  , const char * __restrict  , size_t  ) __attribute__((__nonnull__(1,2)));
   





 

extern __declspec(__nothrow) char *strcat(char * __restrict  , const char * __restrict  ) __attribute__((__nonnull__(1,2)));
   




 
extern __declspec(__nothrow) char *strncat(char * __restrict  , const char * __restrict  , size_t  ) __attribute__((__nonnull__(1,2)));
   






 






 

extern __declspec(__nothrow) int memcmp(const void *  , const void *  , size_t  ) __attribute__((__nonnull__(1,2)));
   





 
extern __declspec(__nothrow) int strcmp(const char *  , const char *  ) __attribute__((__nonnull__(1,2)));
   




 
extern __declspec(__nothrow) int strncmp(const char *  , const char *  , size_t  ) __attribute__((__nonnull__(1,2)));
   






 
extern __declspec(__nothrow) int strcasecmp(const char *  , const char *  ) __attribute__((__nonnull__(1,2)));
   





 
extern __declspec(__nothrow) int strncasecmp(const char *  , const char *  , size_t  ) __attribute__((__nonnull__(1,2)));
   






 
extern __declspec(__nothrow) int strcoll(const char *  , const char *  ) __attribute__((__nonnull__(1,2)));
   







 

extern __declspec(__nothrow) size_t strxfrm(char * __restrict  , const char * __restrict  , size_t  ) __attribute__((__nonnull__(2)));
   













 


#line 185 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\string.h"
extern __declspec(__nothrow) void *memchr(const void *  , int  , size_t  ) __attribute__((__nonnull__(1)));

   





 

#line 201 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\string.h"
extern __declspec(__nothrow) char *strchr(const char *  , int  ) __attribute__((__nonnull__(1)));

   




 

extern __declspec(__nothrow) size_t strcspn(const char *  , const char *  ) __attribute__((__nonnull__(1,2)));
   




 

#line 224 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\string.h"
extern __declspec(__nothrow) char *strpbrk(const char *  , const char *  ) __attribute__((__nonnull__(1,2)));

   




 

#line 239 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\string.h"
extern __declspec(__nothrow) char *strrchr(const char *  , int  ) __attribute__((__nonnull__(1)));

   





 

extern __declspec(__nothrow) size_t strspn(const char *  , const char *  ) __attribute__((__nonnull__(1,2)));
   



 

#line 262 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\string.h"
extern __declspec(__nothrow) char *strstr(const char *  , const char *  ) __attribute__((__nonnull__(1,2)));

   





 

extern __declspec(__nothrow) char *strtok(char * __restrict  , const char * __restrict  ) __attribute__((__nonnull__(2)));
extern __declspec(__nothrow) char *_strtok_r(char *  , const char *  , char **  ) __attribute__((__nonnull__(2,3)));

extern __declspec(__nothrow) char *strtok_r(char *  , const char *  , char **  ) __attribute__((__nonnull__(2,3)));

   

































 

extern __declspec(__nothrow) void *memset(void *  , int  , size_t  ) __attribute__((__nonnull__(1)));
   



 
extern __declspec(__nothrow) char *strerror(int  );
   





 
extern __declspec(__nothrow) size_t strlen(const char *  ) __attribute__((__nonnull__(1)));
   



 

extern __declspec(__nothrow) size_t strlcpy(char *  , const char *  , size_t  ) __attribute__((__nonnull__(1,2)));
   
















 

extern __declspec(__nothrow) size_t strlcat(char *  , const char *  , size_t  ) __attribute__((__nonnull__(1,2)));
   






















 

extern __declspec(__nothrow) void _membitcpybl(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitcpybb(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitcpyhl(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitcpyhb(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitcpywl(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitcpywb(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitmovebl(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitmovebb(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitmovehl(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitmovehb(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitmovewl(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
extern __declspec(__nothrow) void _membitmovewb(void *  , const void *  , int  , int  , size_t  ) __attribute__((__nonnull__(1,2)));
    














































 







#line 494 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\string.h"



 

#line 13 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\applicfg.h"
#line 14 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\applicfg.h"


#line 24 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\applicfg.h"












  



#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\can.h"






 




#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\applicfg.h"






 

#line 95 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\applicfg.h"


#line 13 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\can.h"






 




 




 
typedef struct {
  unsigned short cob_id;	 
  unsigned char rtr;		 
  unsigned char len;		 
  unsigned char data[8];  
} Message;



typedef unsigned char (*canSend_t)(Message *);

#line 43 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\applicfg.h"















































typedef void* CAN_HANDLE;

typedef void* CAN_PORT;




#line 14 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\CANopen.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"






 










 
typedef struct struct_CO_Data CO_Data;

#line 22 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\def.h"






 





#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\config.h"






 












#line 26 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\config.h"
















#line 14 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\def.h"


 
#line 27 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\def.h"

 
#line 36 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\def.h"

 



 
 



 
 
 
#line 57 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\def.h"
    

 
#line 66 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\def.h"

 




 






 










 
#line 106 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\def.h"

 
 
 







 





 
 
 
#line 137 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\def.h"



#line 23 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 24 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\objdictdef.h"






 




 




 
#line 31 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\objdictdef.h"

#line 40 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\objdictdef.h"













 




 







 


 
typedef struct td_subindex
{
    unsigned char                    bAccessType;
    unsigned char                    bDataType;  
    unsigned long                   size;       
    void*                   pObject;    
} subindex;


 
typedef struct td_indextable
{
    subindex*   pSubindex;    
    unsigned char   bSubCount;   


 
    unsigned short   index;
} indextable;

typedef struct s_quick_index{
	unsigned short SDO_SVR;
	unsigned short SDO_CLT;
	unsigned short PDO_RCV;
	unsigned short PDO_RCV_MAP;
	unsigned short PDO_TRS;
	unsigned short PDO_TRS_MAP;
}quick_index;


 
typedef unsigned long (*ODCallback_t)(CO_Data* d, const indextable *, unsigned char bSubindex);
typedef const indextable * (*scanIndexOD_t)(unsigned short wIndex, unsigned long * errorCode, ODCallback_t **Callback);

 

 



#line 25 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\objacces.h"






 










 




 
 



#line 29 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\objacces.h"







typedef unsigned long (*valueRangeTest_t)(unsigned char typeValue, void *Value);
typedef void (* storeODSubIndex_t)(CO_Data* d, unsigned short wIndex, unsigned char bSubindex);
void _storeODSubIndex (CO_Data* d, unsigned short wIndex, unsigned char bSubindex);

















  
unsigned char accessDictionaryError(unsigned short index, unsigned char subIndex, 
			   unsigned long sizeDataDict, unsigned long sizeDataGiven, unsigned long code);








































 
unsigned long _getODentry( CO_Data* d,
                   unsigned short wIndex,
                   unsigned char bSubindex,
                   void * pDestData,
                   unsigned long * pExpectedSize,
                   unsigned char * pDataType,
                   unsigned char checkAccess,
                   unsigned char endianize);





















 





























 























 
unsigned long _setODentry( CO_Data* d,
                   unsigned short wIndex,
                   unsigned char bSubindex,
                   void * pSourceData,
                   unsigned long * pExpectedSize,
                   unsigned char checkAccess,
                   unsigned char endianize);



























 
































 












 
 const indextable * scanIndexOD (CO_Data* d, unsigned short wIndex, unsigned long *errorCode, ODCallback_t **Callback);

unsigned long RegisterSetODentryCallBack(CO_Data* d, unsigned short wIndex, unsigned char bSubindex, ODCallback_t Callback);





#line 26 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\sdo.h"






 



 
 





 
 



struct struct_s_transfer;

#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\timer.h"






 




#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\timerscfg.h"






 

























#line 13 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\timer.h"
#line 14 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\timer.h"



#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"






 

#line 286 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"


#line 18 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\timer.h"

 







typedef void (*TimerCallback_t)(CO_Data* d, unsigned long id);

struct struct_s_timer_entry {
	unsigned char state;
	CO_Data* d;
	TimerCallback_t callback;  
	unsigned long id;  
	unsigned long val;
	unsigned long interval;  
};

typedef struct struct_s_timer_entry s_timer_entry;

 
 









 
short SetAlarm(CO_Data* d, unsigned long id, TimerCallback_t callback, unsigned long value, unsigned long period);






 
short DelAlarm(short handle);

void TimeDispatch(void);





 
void setTimer(unsigned long value);





 
unsigned long getElapsedTime(void);

#line 26 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\sdo.h"

typedef void (*SDOCallback_t)(CO_Data* d, unsigned char nodeId);





 

struct struct_s_transfer {
  unsigned char           nodeId;      

  unsigned char           whoami;      
  unsigned char           state;       
  unsigned char           toggle;	
  unsigned long          abortCode;   
   
   
  unsigned short          index;
  unsigned char           subIndex;
  unsigned long          count;       
  unsigned long          offset;     




 
  unsigned char           data [32];
  unsigned char           dataType;   


 
  short   timer;      




 
  SDOCallback_t Callback;    
};
typedef struct struct_s_transfer s_transfer;


#line 70 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\sdo.h"


struct BODY{
    unsigned char data[8];  
};

 
struct struct_s_SDO {
  unsigned char nodeId;		 
  struct BODY body;
};


typedef struct struct_s_SDO s_SDO;






 
void SDOTimeoutAlarm(CO_Data* d, unsigned long id);




 
void resetSDO (CO_Data* d);







 
unsigned long SDOlineToObjdict (CO_Data* d, unsigned char line);






 
unsigned long objdictToSDOline (CO_Data* d, unsigned char line);








 
unsigned char lineToSDO (CO_Data* d, unsigned char line, unsigned long nbBytes, unsigned char * data);








 
unsigned char SDOtoLine (CO_Data* d, unsigned char line, unsigned long nbBytes, unsigned char * data);















 
unsigned char failedSDO (CO_Data* d, unsigned char nodeId, unsigned char whoami, unsigned short index, unsigned char subIndex, unsigned long abortCode);





 
void resetSDOline (CO_Data* d, unsigned char line);










 
unsigned char initSDOline (CO_Data* d, unsigned char line, unsigned char nodeId, unsigned short index, unsigned char subIndex, unsigned char state);










 
unsigned char getSDOfreeLine (CO_Data* d, unsigned char whoami, unsigned char *line);









 
unsigned char getSDOlineOnUse (CO_Data* d, unsigned char nodeId, unsigned char whoami, unsigned char *line);






 
unsigned char closeSDOtransfer (CO_Data* d, unsigned char nodeId, unsigned char whoami);







 
unsigned char getSDOlineRestBytes (CO_Data* d, unsigned char line, unsigned long * nbBytes);







 
unsigned char setSDOlineRestBytes (CO_Data* d, unsigned char line, unsigned long nbBytes);







 
unsigned char sendSDO (CO_Data* d, unsigned char whoami, s_SDO sdo);














 
unsigned char sendSDOabort (CO_Data* d, unsigned char whoami, unsigned char nodeId, unsigned short index, unsigned char subIndex, unsigned long abortCode);










 
unsigned char proceedSDO (CO_Data* d, Message *m);















 
unsigned char writeNetworkDict (CO_Data* d, unsigned char nodeId, unsigned short index,
		       unsigned char subIndex, unsigned long count, unsigned char dataType, void *data);


















 
unsigned char writeNetworkDictCallBack (CO_Data* d, unsigned char nodeId, unsigned short index,
		       unsigned char subIndex, unsigned long count, unsigned char dataType, void *data, SDOCallback_t Callback);





















 
unsigned char writeNetworkDictCallBackAI (CO_Data* d, unsigned char nodeId, unsigned short index,
		       unsigned char subIndex, unsigned long count, unsigned char dataType, void *data, SDOCallback_t Callback, unsigned char endianize);













 
unsigned char readNetworkDict (CO_Data* d, unsigned char nodeId, unsigned short index, unsigned char subIndex, unsigned char dataType);
















 
unsigned char readNetworkDictCallback (CO_Data* d, unsigned char nodeId, unsigned short index, unsigned char subIndex, unsigned char dataType, SDOCallback_t Callback);
















 
unsigned char readNetworkDictCallbackAI (CO_Data* d, unsigned char nodeId, unsigned short index, unsigned char subIndex, unsigned char dataType, SDOCallback_t Callback);


























 
unsigned char getReadResultNetworkDict (CO_Data* d, unsigned char nodeId, void* data, unsigned long *size, unsigned long * abortCode);


























 
unsigned char getWriteResultNetworkDict (CO_Data* d, unsigned char nodeId, unsigned long * abortCode);

#line 27 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\pdo.h"






 





 
 



#line 19 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\pdo.h"
#line 20 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\pdo.h"

#line 22 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\pdo.h"

typedef struct struct_s_PDO_status s_PDO_status;

#line 26 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\pdo.h"

 



 
struct struct_s_PDO_status {
  unsigned char transmit_type_parameter;
  short event_timer;
  short inhibit_timer;
  Message last_message;
};






 
#line 53 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\pdo.h"









 
unsigned char buildPDO(CO_Data* d, unsigned char numPdo, Message *pdo);











 
unsigned char sendPDOrequest( CO_Data* d, unsigned short RPDOIndex );







 
unsigned char proceedPDO (CO_Data* d, Message *m);








 
unsigned char sendPDOevent (CO_Data* d);
unsigned char sendOnePDOevent (CO_Data* d, unsigned long pdoNum);







 
unsigned char _sendPDOevent(CO_Data* d, unsigned char isSyncEvent);




 
void PDOInit(CO_Data* d);




 
void PDOStop(CO_Data* d);






 
void PDOEventTimerAlarm(CO_Data* d, unsigned long pdoNum);






 
void PDOInhibitTimerAlarm(CO_Data* d, unsigned long pdoNum);

 
void CopyBits(unsigned char NbBits, unsigned char* SrcByteIndex, unsigned char SrcBitIndex, unsigned char SrcBigEndian, unsigned char* DestByteIndex, unsigned char DestBitIndex, unsigned char DestBigEndian);
#line 28 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\states.h"






 



 
 



#line 17 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\states.h"









 
 
enum enum_nodeState {
  Initialisation  = 0x00, 
  Disconnected    = 0x01,
  Connecting      = 0x02,
  Preparing       = 0x02,
  Stopped         = 0x04,
  Operational     = 0x05,
  Pre_operational = 0x7F,
  Unknown_state   = 0x0F
};

typedef enum enum_nodeState e_nodeState;

typedef struct
{
	signed char csBoot_Up;
	signed char csSDO;
	signed char csEmergency;
	signed char csSYNC;
	signed char csHeartbeat;
	signed char csPDO;
	signed char csLSS;
} s_state_communication;




 
typedef void (*initialisation_t)(CO_Data*);
typedef void (*preOperational_t)(CO_Data*);
typedef void (*operational_t)(CO_Data*);
typedef void (*stopped_t)(CO_Data*);





 
void _initialisation(CO_Data* d);





 
void _preOperational(CO_Data* d);





 
void _operational(CO_Data* d);





 
void _stopped(CO_Data* d);



#line 92 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\states.h"

 


unsigned long Save_All_Parameters_callback(CO_Data* d, const indextable * unsused_indextable, unsigned char unsused_bSubindex);
unsigned long Save_Communication_Parameters_callback(CO_Data* d, const indextable * unsused_indextable, unsigned char unsused_bSubindex);
unsigned long Save_Application_Parameters_callback(CO_Data* d, const indextable * unsused_indextable, unsigned char unsused_bSubindex);
unsigned long Save_Manufacturer_Parameters_callback(CO_Data* d, const indextable * unsused_indextable, unsigned char unsused_bSubindex);







 
void canDispatch(CO_Data* d, Message *m);






 
e_nodeState getState (CO_Data* d);







 
unsigned char setState (CO_Data* d, e_nodeState newState);






 
unsigned char getNodeId (CO_Data* d);






 
void setNodeId (CO_Data* d, unsigned char nodeId);




 
void initPreOperationalMode (CO_Data* d);

#line 29 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\lifegrd.h"






 







 
					 




#line 22 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\lifegrd.h"

typedef void (*heartbeatError_t)(CO_Data*, unsigned char);
void _heartbeatError(CO_Data* d, unsigned char heartbeatID);

typedef void (*post_SlaveBootup_t)(CO_Data*, unsigned char);
void _post_SlaveBootup(CO_Data* d, unsigned char SlaveID);

#line 30 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\lifegrd.h"



 









 
e_nodeState getNodeState (CO_Data* d, unsigned char nodeId);






 
void heartbeatInit(CO_Data* d);




 
void heartbeatStop(CO_Data* d);








 
void proceedNODE_GUARD (CO_Data* d, Message* m);

#line 30 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\sync.h"






 





 
					 



void startSYNC(CO_Data* d);

void stopSYNC(CO_Data* d);

typedef void (*post_sync_t)(CO_Data*);
void _post_sync(CO_Data* d);

typedef void (*post_TPDO_t)(CO_Data*);
void _post_TPDO(CO_Data* d);





 
unsigned char sendSYNC (CO_Data* d);





 
unsigned char sendSYNCMessage(CO_Data* d);








 
unsigned char proceedSYNC (CO_Data* d);

#line 31 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\nmtSlave.h"






 




 
 



#line 18 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\nmtSlave.h"
#line 19 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\nmtSlave.h"








 
void proceedNMTstateChange (CO_Data* d, Message * m);






 
unsigned char slaveSendBootUp (CO_Data* d);

unsigned char pdoRstore(CO_Data* d);
#line 32 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\nmtMaster.h"






 



 



 
 



#line 21 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\nmtMaster.h"

























 
unsigned char masterSendNMTstateChange (CO_Data* d, unsigned char nodeId, unsigned char cs);










 
unsigned char masterSendNMTnodeguard (CO_Data* d, unsigned char nodeId);








 
void masterRequestNodeState (CO_Data* d, unsigned char nodeId);


#line 33 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\emcy.h"






 









 
 



 
					 




#line 29 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\emcy.h"


 
typedef enum enum_errorState {
  Error_free		= 0x00, 
  Error_occurred	= 0x01
} e_errorState;

typedef struct {
	unsigned short errCode;
	unsigned char errRegMask;
	unsigned char active;
} s_errors;

#line 44 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\emcy.h"


typedef void (*post_emcy_t)(CO_Data* d, unsigned char nodeID, unsigned short errCode, unsigned char errReg);
void _post_emcy(CO_Data* d, unsigned char nodeID, unsigned short errCode, unsigned char errReg);



 









 
unsigned char EMCY_setError(CO_Data* d, unsigned short errCode, unsigned char errRegMask, unsigned short addInfo);






 
void EMCY_errorRecovered(CO_Data* d, unsigned short errCode);





 
void emergencyInit(CO_Data* d);





 
void emergencyStop(CO_Data* d);






 
void proceedEMCY(CO_Data* d, Message* m);

#line 34 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\lss.h"






 










 
					 













 
#line 40 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\lss.h"
 




 





 
#line 62 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\lss.h"

 





typedef void (*LSSCallback_t)(CO_Data* d, unsigned char command); 

typedef void (*lss_StoreConfiguration_t)(CO_Data* d,unsigned char*,unsigned char*);






struct struct_lss_transfer;



#line 90 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\lss.h"



 

struct struct_lss_transfer {
  unsigned char          state;       
  unsigned char 			command;      
  unsigned char			mode;        
  
  unsigned long 		dat1;		 
  unsigned char			dat2; 
  
  unsigned char nodeID;               
  unsigned char addr_sel_match;    	 
  unsigned char addr_ident_match;     

  char *baudRate;           
 
  unsigned short switchDelay;		 
  unsigned char  switchDelayState;    
  CAN_PORT canHandle_t;
    
                               
  short timerMSG;	  


 
                             
  short timerSDELAY;	  


 
                              
  LSSCallback_t Callback;    
  
  unsigned char LSSanswer;			 

#line 144 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\lss.h"
};


typedef struct struct_lss_transfer lss_transfer_t;



  


void startLSS(CO_Data* d);
void stopLSS(CO_Data* d);






 
unsigned char sendLSS (CO_Data* d, unsigned char command,void *dat1, void *dat2);






 
 
unsigned char sendLSSMessage(CO_Data* d, unsigned char command,  void *dat1, void *dat2);





 
unsigned char proceedLSS_Master (CO_Data* d, Message* m );




 
unsigned char proceedLSS_Slave (CO_Data* d, Message* m );





 













 
unsigned char configNetworkNode (CO_Data* d, unsigned char command, void *dat1, void* dat2, LSSCallback_t Callback);




















 
unsigned char getConfigResultNetworkNode (CO_Data* d, unsigned char command, unsigned long* dat1, unsigned char* dat2);

#line 36 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"





 
struct struct_CO_Data {
	 
	unsigned char *bDeviceNodeId;
	const indextable *objdict;
	s_PDO_status *PDO_status;
	const quick_index *firstIndex;
	const quick_index *lastIndex;
	const unsigned short *ObjdictSize;
	const unsigned char *iam_a_slave;
	valueRangeTest_t valueRangeTest;
	
	 
	s_transfer transfers[1];
	 

	 
	e_nodeState nodeState;
	s_state_communication CurrentCommunicationState;
	initialisation_t initialisation;
	preOperational_t preOperational;
	operational_t operational;
	stopped_t stopped;
     void (*NMT_Slave_Node_Reset_Callback)(CO_Data*);
     void (*NMT_Slave_Communications_Reset_Callback)(CO_Data*);
     
	 
	unsigned short *GuardTime;
	unsigned char *LifeTimeFactor;
	short LifeGuardTimer;
	unsigned char *ConsumerHeartbeatCount;
	unsigned long *ConsumerHeartbeatEntries;
	short *ConsumerHeartBeatTimers;
	unsigned short *ProducerHeartBeatTime;
	short ProducerHeartBeatTimer;
	heartbeatError_t heartbeatError;
	e_nodeState NMTable[128]; 

	 
	short syncTimer;
	unsigned long *COB_ID_Sync;
	unsigned long *Sync_Cycle_Period;
	 
	post_sync_t post_sync;
	post_TPDO_t post_TPDO;
	post_SlaveBootup_t post_SlaveBootup;
	
	 
	unsigned char toggle;
	CAN_PORT canHandle;	
	scanIndexOD_t scanIndexOD;
	storeODSubIndex_t storeODSubIndex; 

	 
	unsigned long *obj1010_Save_All_Parameters;
	unsigned long *obj1010_Save_Communication_Parameters;
	unsigned long *obj1010_Save_Application_Parameters;
	unsigned long *obj1010_Save_Manufacturer_Parameters;
	
	 
    const indextable* dcf_odentry;
	unsigned char* dcf_cursor;
	unsigned long dcf_entries_count;
	unsigned char dcf_request;
	
	 
	e_errorState error_state;
	unsigned char error_history_size;
	unsigned char* error_number;
	unsigned long* error_first_element;
	unsigned char* error_register;
    unsigned long* error_cobid;
	s_errors error_data[8];
	post_emcy_t post_emcy;
	

	 
	lss_transfer_t lss_transfer;
	lss_StoreConfiguration_t lss_StoreConfiguration;

};



#line 140 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"

#line 147 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"
	


#line 163 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"

#line 187 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"


 
 
#line 280 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\data.h"








#line 15 "..\\40_COMM_CANopen\\23.COMM_CANopen_Drive\\CANopen.h"


extern unsigned char CANopen_LifeGuard_TimeOut;
extern signed char FD_ObjDict_obj1008[10]; 

void initTimer(void);
unsigned char canSend(CAN_PORT notused, Message *m);
unsigned char canChangeBaudRate(CAN_PORT port, char* baud);

#line 16 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\can_STM32.h"



#line 5 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\can_STM32.h"
#line 6 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\can_STM32.h"
#line 7 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\can_STM32.h"

extern u16 CANopen_EN;
extern u8	ExCAN_RxBuf[7]; 
extern u16	ExCANTxOKFlag;
extern u16	ExCANRxFullFlag;
extern u16	CommAddr;
extern u16	CANAddr;

void CAN_TXFrame(u8* ExCAN_TxBuf);	

unsigned char canInit(unsigned int bitrate);
unsigned char canSend(CAN_PORT notused, Message *m);
unsigned char canReceive(Message *m);
unsigned char canChangeBaudRate( CAN_HANDLE fd, char* baud);

#line 17 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\store_STM32.h"






 






#line 15 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\store_STM32.h"
#line 16 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\store_STM32.h"
#line 17 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\store_STM32.h"
#line 18 "..\\40_COMM_CANopen\\23.COMM_CANopen_Init\\store_STM32.h"



 

extern unsigned long FD_ObjDict_obj1006;	 

extern unsigned char FD_ObjDict_obj100D;   
extern unsigned short FD_ObjDict_obj1017;   


 
extern unsigned long FD_ObjDict_obj1400_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1400_Transmission_Type;
extern unsigned short FD_ObjDict_obj1400_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1400_Event_Timer;

 
extern unsigned long FD_ObjDict_obj1401_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1401_Transmission_Type;
extern unsigned short FD_ObjDict_obj1401_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1401_Event_Timer;

 
extern unsigned long FD_ObjDict_obj1402_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1402_Transmission_Type;
extern unsigned short FD_ObjDict_obj1402_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1402_Event_Timer;

 
extern unsigned long FD_ObjDict_obj1403_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1403_Transmission_Type;
extern unsigned short FD_ObjDict_obj1403_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1403_Event_Timer;

 
extern unsigned long FD_ObjDict_obj1600[];

 
extern unsigned long FD_ObjDict_obj1601[];

 
extern unsigned long FD_ObjDict_obj1602[];

 
extern unsigned long FD_ObjDict_obj1603[];



 
extern unsigned long FD_ObjDict_obj1800_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1800_Transmission_Type;
extern unsigned short FD_ObjDict_obj1800_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1800_Event_Timer;

 
extern unsigned long FD_ObjDict_obj1801_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1801_Transmission_Type;
extern unsigned short FD_ObjDict_obj1801_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1801_Event_Timer;

 
extern unsigned long FD_ObjDict_obj1802_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1802_Transmission_Type;
extern unsigned short FD_ObjDict_obj1802_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1802_Event_Timer;

 
extern unsigned long FD_ObjDict_obj1803_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1803_Transmission_Type;
extern unsigned short FD_ObjDict_obj1803_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1803_Event_Timer;

 
extern unsigned long FD_ObjDict_obj1804_COB_ID_used_by_PDO;
extern unsigned char FD_ObjDict_obj1804_Transmission_Type;
extern unsigned short FD_ObjDict_obj1804_Inhibit_Time;

extern unsigned short FD_ObjDict_obj1804_Event_Timer;
 
extern unsigned long FD_ObjDict_obj1A00[];

 
extern unsigned long FD_ObjDict_obj1A01[];

 
extern unsigned long FD_ObjDict_obj1A02[];

 
extern unsigned long FD_ObjDict_obj1A03[];





unsigned long CO_FLASH_Save_Parameters(CO_Data* d, unsigned char target);		

void CO_FLASH_Load_Parameters(void);		






#line 18 "..\\23_FUNC_Para\\ExternPrototype.h"
#line 1 "..\\40_COMM_CANopen\\23.COMM_CANopen_Eds\\FD_ObjDict.h"

 




#line 8 "..\\40_COMM_CANopen\\23.COMM_CANopen_Eds\\FD_ObjDict.h"

 
unsigned long FD_ObjDict_valueRangeTest (unsigned char typeValue, void * value);
const indextable * FD_ObjDict_scanIndexOD (unsigned short wIndex, unsigned long * errorCode, ODCallback_t **callbacks);

 
extern CO_Data FD_ObjDict_Data;
extern unsigned short TxPDO_TxPDO_channel01;		 
extern unsigned short TxPDO_TxPDO_channel02;		 
extern unsigned short TxPDO_TxPDO_channel03;		 
extern unsigned short TxPDO_TxPDO_channel04;		 
extern unsigned short TxPDO_TxPDO_channel05;		 
extern unsigned short TxPDO_TxPDO_channel06;		 
extern unsigned short TxPDO_TxPDO_channel07;		 
extern unsigned short TxPDO_TxPDO_channel08;		 
extern unsigned short TxPDO_TxPDO_channel09;		 
extern unsigned short TxPDO_TxPDO_channel0A;		 
extern unsigned short TxPDO_TxPDO_channel0B;		 
extern unsigned short TxPDO_TxPDO_channel0C;		 
extern unsigned short TxPDO_TxPDO_channel0D;		 
extern unsigned short TxPDO_TxPDO_channel0E;		 
extern unsigned short TxPDO_TxPDO_channel0F;		 
extern unsigned short TxPDO_TxPDO_channel10;		 
extern unsigned short RxPDO_RxPDO_channel01;		 
extern unsigned short RxPDO_RxPDO_channel02;		 
extern unsigned short RxPDO_RxPDO_channel03;		 
extern unsigned short RxPDO_RxPDO_channel04;		 
extern unsigned short RxPDO_RxPDO_channel05;		 
extern unsigned short RxPDO_RxPDO_channel06;		 
extern unsigned short RxPDO_RxPDO_channel07;		 
extern unsigned short RxPDO_RxPDO_channel08;		 
extern unsigned short RxPDO_RxPDO_channel09;		 
extern unsigned short RxPDO_RxPDO_channel0A;		 
extern unsigned short RxPDO_RxPDO_channel0B;		 
extern unsigned short RxPDO_RxPDO_channel0C;		 
extern unsigned short RxPDO_RxPDO_channel0D;		 
extern unsigned short RxPDO_RxPDO_channel0E;		 
extern unsigned short RxPDO_RxPDO_channel0F;		 
extern unsigned short RxPDO_RxPDO_channel10;		 
extern unsigned short SDO_SDO_variable01;		 
extern unsigned short SDO_SDO_variable02;		 
extern unsigned short SDO_SDO_variable03;		 
extern unsigned short SDO_SDO_variable04;		 
extern unsigned short SDO_SDO_variable05;		 
extern unsigned short SDO_SDO_variable06;		 
extern unsigned short SDO_SDO_variable07;		 
extern unsigned short SDO_SDO_variable08;		 
extern unsigned short SDO_SDO_variable09;		 
extern unsigned short SDO_SDO_variable0A;		 
extern unsigned short SDO_SDO_variable0B;		 
extern unsigned short SDO_SDO_variable0C;		 
extern unsigned short SDO_SDO_variable0D;		 
extern unsigned short SDO_SDO_variable0E;		 
extern unsigned short SDO_SDO_variable0F;		 
extern unsigned short SDO_SDO_variable10;		 

#line 19 "..\\23_FUNC_Para\\ExternPrototype.h"
				


extern u32  CPU_SR_Save(void);
extern void CPU_SR_Restore(u32 cpu_sr);








#line 38 "..\\23_FUNC_Para\\ExternPrototype.h"




































































#line 122 "..\\23_FUNC_Para\\ExternPrototype.h"

#line 135 "..\\23_FUNC_Para\\ExternPrototype.h"







extern u8 CommuType;  			 			
extern u8 TxToPCCompleteFlag;   			

extern u32 cpu_sr;
extern s32 DspSet;	
extern u16 PcCtrlSet;							
extern u16 PcCtrl;								
extern u16 PcCtrlFlag;							
extern s16 PcSet;								
extern union SLOWTIMEFLAG SlowTimeBaseFlag;
extern struct SysPara SysParaTable[];			
extern struct SysPara SysParaTable2[];			
extern DefaultSysParaType DefaultParaTable[];

extern u8 EraseFlash(u32 StartAddr, u8 FlashNum);
extern void WriteHalfWordToFlash(u32 StartAddr, u16* pWrData, u32 Len);
extern void InitErrRecord(void);
extern void ReadErrRecord(void);
extern void WriteErrRecord(void);

u16 CRC16(u8 *ptr, u8 len);
u16	ParaProcess(u16 ProcessCode,u16 ParaID,u16 NewPara);
s16 SavePara(u16 Mode);	   
s16	GetMotoTemp(u16 AdcVal);
u16 IsMotoHot(void);      						
u16 IsMotoOffLine(void);  						
u16	IsWaitStatus(void);
u16 GetSaveMode(void);							

void ParaInit(void);
void ChangePara(void);
void CabinetTempMeasureInit(u8 CabNum);			
void Task1(void);								
void Task2(void);								
void GPIO_Configuration(void);
void IoHandle(void);
void SysINit(void);
void UserMainTask(void);
void InUartOverHandel(void);
void InUartDataProcess(void);	
void InUart_Configuration(void);
void SendParaPackToDsp(void);
void RealTimeDataFilter(void);
void EraseErrRecord(void);
void UpdateInUartTxFrame(u16 Cmd,u16 Data);		
void ExUartOverHandel(void);
void ExUart6OverHandel(void);
void ChangeCommAddr(unsigned int NewBDR);		
void ChangeCommBDR(unsigned int NewBDR);		
void ExUartDataProcess(void);					
void ExUart1_Configuration(void);
void ExUart4_Configuration(void);
void ResetSaveFlag(void);
void SaveAttrToFlash(u32 StartAddr);		
void SaveParaToFlash(u32 StartAddr);
void TIM_Configuration(void);
		
#line 629 "..\\23_FUNC_Para\\ExternPrototype.h"
            	                      		
#line 820 "..\\23_FUNC_Para\\ExternPrototype.h"
            	                           		
#line 842 "..\\23_FUNC_Para\\ExternPrototype.h"
            	                      			
#line 921 "..\\23_FUNC_Para\\ExternPrototype.h"

#line 2 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 3 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\28_FUNC_TimeBase\\TimeBase.h"



#line 5 "..\\28_FUNC_TimeBase\\TimeBase.h"





struct SLOWTIME_FLAG_BIT{
unsigned int INUART:1;			
unsigned int EXUART:1;			
unsigned int SLOW:1;			
unsigned int resvd1:13;			
};

union SLOWTIMEFLAG{
struct SLOWTIME_FLAG_BIT bit;
unsigned int all;
};

void TIM3_Configuration(void);
void TIM4_Configuration(void);
void TIM5_Configuration(void);
void TIM7_Configuration(void);



#line 4 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"




 





 












 








 






#line 48 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"

#line 62 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"

   




 















 
#line 93 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"











 





extern __softfp unsigned __ARM_dcmp4(double  , double  );
extern __softfp unsigned __ARM_fcmp4(float  , float  );
    




 

extern __declspec(__nothrow) __softfp int __ARM_fpclassifyf(float  );
extern __declspec(__nothrow) __softfp int __ARM_fpclassify(double  );
     
     

static inline __declspec(__nothrow) __softfp int __ARM_isfinitef(float __x)
{
    return (((*(unsigned *)&(__x)) >> 23) & 0xff) != 0xff;
}
static inline __declspec(__nothrow) __softfp int __ARM_isfinite(double __x)
{
    return (((*(1 + (unsigned *)&(__x))) >> 20) & 0x7ff) != 0x7ff;
}
     
     

static inline __declspec(__nothrow) __softfp int __ARM_isinff(float __x)
{
    return ((*(unsigned *)&(__x)) << 1) == 0xff000000;
}
static inline __declspec(__nothrow) __softfp int __ARM_isinf(double __x)
{
    return (((*(1 + (unsigned *)&(__x))) << 1) == 0xffe00000) && ((*(unsigned *)&(__x)) == 0);
}
     
     

static inline __declspec(__nothrow) __softfp int __ARM_islessgreaterf(float __x, float __y)
{
    unsigned __f = __ARM_fcmp4(__x, __y) >> 28;
    return (__f == 8) || (__f == 2);  
}
static inline __declspec(__nothrow) __softfp int __ARM_islessgreater(double __x, double __y)
{
    unsigned __f = __ARM_dcmp4(__x, __y) >> 28;
    return (__f == 8) || (__f == 2);  
}
    


 

static inline __declspec(__nothrow) __softfp int __ARM_isnanf(float __x)
{
    return (0x7f800000 - ((*(unsigned *)&(__x)) & 0x7fffffff)) >> 31;
}
static inline __declspec(__nothrow) __softfp int __ARM_isnan(double __x)
{
    unsigned __xf = (*(1 + (unsigned *)&(__x))) | (((*(unsigned *)&(__x)) == 0) ? 0 : 1);
    return (0x7ff00000 - (__xf & 0x7fffffff)) >> 31;
}
     
     

static inline __declspec(__nothrow) __softfp int __ARM_isnormalf(float __x)
{
    unsigned __xe = ((*(unsigned *)&(__x)) >> 23) & 0xff;
    return (__xe != 0xff) && (__xe != 0);
}
static inline __declspec(__nothrow) __softfp int __ARM_isnormal(double __x)
{
    unsigned __xe = ((*(1 + (unsigned *)&(__x))) >> 20) & 0x7ff;
    return (__xe != 0x7ff) && (__xe != 0);
}
     
     

static inline __declspec(__nothrow) __softfp int __ARM_signbitf(float __x)
{
    return (*(unsigned *)&(__x)) >> 31;
}
static inline __declspec(__nothrow) __softfp int __ARM_signbit(double __x)
{
    return (*(1 + (unsigned *)&(__x))) >> 31;
}
     
     








#line 211 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"



   
  typedef float float_t;
  typedef double double_t;







extern const int math_errhandling;



extern __declspec(__nothrow) double acos(double  );
    
    
    
extern __declspec(__nothrow) double asin(double  );
    
    
    
    

extern __declspec(__nothrow) __pure double atan(double  );
    
    

extern __declspec(__nothrow) double atan2(double  , double  );
    
    
    
    

extern __declspec(__nothrow) double cos(double  );
    
    
    
    
extern __declspec(__nothrow) double sin(double  );
    
    
    
    

extern void __use_accurate_range_reduction(void);
    
    

extern __declspec(__nothrow) double tan(double  );
    
    
    
    

extern __declspec(__nothrow) double cosh(double  );
    
    
    
    
extern __declspec(__nothrow) double sinh(double  );
    
    
    
    
    

extern __declspec(__nothrow) __pure double tanh(double  );
    
    

extern __declspec(__nothrow) double exp(double  );
    
    
    
    
    

extern __declspec(__nothrow) double frexp(double  , int *  ) __attribute__((__nonnull__(2)));
    
    
    
    
    
    

extern __declspec(__nothrow) double ldexp(double  , int  );
    
    
    
    
extern __declspec(__nothrow) double log(double  );
    
    
    
    
    
extern __declspec(__nothrow) double log10(double  );
    
    
    
extern __declspec(__nothrow) double modf(double  , double *  ) __attribute__((__nonnull__(2)));
    
    
    
    

extern __declspec(__nothrow) double pow(double  , double  );
    
    
    
    
    
    
extern __declspec(__nothrow) double sqrt(double  );
    
    
    




    inline double _sqrt(double __x) { return sqrt(__x); }


    inline float _sqrtf(float __x) { return __sqrtf(__x); }



    



 

extern __declspec(__nothrow) __pure double ceil(double  );
    
    
extern __declspec(__nothrow) __pure double fabs(double  );
    
    

extern __declspec(__nothrow) __pure double floor(double  );
    
    

extern __declspec(__nothrow) double fmod(double  , double  );
    
    
    
    
    

    









 



extern __declspec(__nothrow) double acosh(double  );
    

 
extern __declspec(__nothrow) double asinh(double  );
    

 
extern __declspec(__nothrow) double atanh(double  );
    

 
extern __declspec(__nothrow) double cbrt(double  );
    

 
inline __declspec(__nothrow) __pure double copysign(double __x, double __y)
    

 
{
    (*(1 + (unsigned *)&(__x))) = ((*(1 + (unsigned *)&(__x))) & 0x7fffffff) | ((*(1 + (unsigned *)&(__y))) & 0x80000000);
    return __x;
}
inline __declspec(__nothrow) __pure float copysignf(float __x, float __y)
    

 
{
    (*(unsigned *)&(__x)) = ((*(unsigned *)&(__x)) & 0x7fffffff) | ((*(unsigned *)&(__y)) & 0x80000000);
    return __x;
}
extern __declspec(__nothrow) double erf(double  );
    

 
extern __declspec(__nothrow) double erfc(double  );
    

 
extern __declspec(__nothrow) double expm1(double  );
    

 



    

 






#line 445 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"


extern __declspec(__nothrow) double hypot(double  , double  );
    




 
extern __declspec(__nothrow) int ilogb(double  );
    

 
extern __declspec(__nothrow) int ilogbf(float  );
    

 
extern __declspec(__nothrow) int ilogbl(long double  );
    

 







    

 





    



 





    



 





    

 





    



 





    



 





    



 





    

 





    

 





    


 

extern __declspec(__nothrow) double lgamma (double  );
    


 
extern __declspec(__nothrow) double log1p(double  );
    

 
extern __declspec(__nothrow) double logb(double  );
    

 
extern __declspec(__nothrow) float logbf(float  );
    

 
extern __declspec(__nothrow) long double logbl(long double  );
    

 
extern __declspec(__nothrow) double nextafter(double  , double  );
    


 
extern __declspec(__nothrow) float nextafterf(float  , float  );
    


 
extern __declspec(__nothrow) long double nextafterl(long double  , long double  );
    


 
extern __declspec(__nothrow) double nexttoward(double  , long double  );
    


 
extern __declspec(__nothrow) float nexttowardf(float  , long double  );
    


 
extern __declspec(__nothrow) long double nexttowardl(long double  , long double  );
    


 
extern __declspec(__nothrow) double remainder(double  , double  );
    

 
extern __declspec(__nothrow) __pure double rint(double  );
    

 
extern __declspec(__nothrow) double scalbln(double  , long int  );
    

 
extern __declspec(__nothrow) float scalblnf(float  , long int  );
    

 
extern __declspec(__nothrow) long double scalblnl(long double  , long int  );
    

 
extern __declspec(__nothrow) double scalbn(double  , int  );
    

 
extern __declspec(__nothrow) float scalbnf(float  , int  );
    

 
extern __declspec(__nothrow) long double scalbnl(long double  , int  );
    

 




    

 



 
extern __declspec(__nothrow) __pure float _fabsf(float);  
inline __declspec(__nothrow) __pure float fabsf(float __f) { return _fabsf(__f); }
extern __declspec(__nothrow) float sinf(float  );
extern __declspec(__nothrow) float cosf(float  );
extern __declspec(__nothrow) float tanf(float  );
extern __declspec(__nothrow) float acosf(float  );
extern __declspec(__nothrow) float asinf(float  );
extern __declspec(__nothrow) float atanf(float  );
extern __declspec(__nothrow) float atan2f(float  , float  );
extern __declspec(__nothrow) float sinhf(float  );
extern __declspec(__nothrow) float coshf(float  );
extern __declspec(__nothrow) float tanhf(float  );
extern __declspec(__nothrow) float expf(float  );
extern __declspec(__nothrow) float logf(float  );
extern __declspec(__nothrow) float log10f(float  );
extern __declspec(__nothrow) float powf(float  , float  );
extern __declspec(__nothrow) float sqrtf(float  );
extern __declspec(__nothrow) float ldexpf(float  , int  );
extern __declspec(__nothrow) float frexpf(float  , int *  ) __attribute__((__nonnull__(2)));
extern __declspec(__nothrow) __pure float ceilf(float  );
extern __declspec(__nothrow) __pure float floorf(float  );
extern __declspec(__nothrow) float fmodf(float  , float  );
extern __declspec(__nothrow) float modff(float  , float *  ) __attribute__((__nonnull__(2)));

 
 













 
__declspec(__nothrow) long double acosl(long double );
__declspec(__nothrow) long double asinl(long double );
__declspec(__nothrow) long double atanl(long double );
__declspec(__nothrow) long double atan2l(long double , long double );
__declspec(__nothrow) long double ceill(long double );
__declspec(__nothrow) long double cosl(long double );
__declspec(__nothrow) long double coshl(long double );
__declspec(__nothrow) long double expl(long double );
__declspec(__nothrow) long double fabsl(long double );
__declspec(__nothrow) long double floorl(long double );
__declspec(__nothrow) long double fmodl(long double , long double );
__declspec(__nothrow) long double frexpl(long double , int* ) __attribute__((__nonnull__(2)));
__declspec(__nothrow) long double ldexpl(long double , int );
__declspec(__nothrow) long double logl(long double );
__declspec(__nothrow) long double log10l(long double );
__declspec(__nothrow) long double modfl(long double  , long double *  ) __attribute__((__nonnull__(2)));
__declspec(__nothrow) long double powl(long double , long double );
__declspec(__nothrow) long double sinl(long double );
__declspec(__nothrow) long double sinhl(long double );
__declspec(__nothrow) long double sqrtl(long double );
__declspec(__nothrow) long double tanl(long double );
__declspec(__nothrow) long double tanhl(long double );





 
extern __declspec(__nothrow) float acoshf(float  );
__declspec(__nothrow) long double acoshl(long double );
extern __declspec(__nothrow) float asinhf(float  );
__declspec(__nothrow) long double asinhl(long double );
extern __declspec(__nothrow) float atanhf(float  );
__declspec(__nothrow) long double atanhl(long double );
__declspec(__nothrow) long double copysignl(long double , long double );
extern __declspec(__nothrow) float cbrtf(float  );
__declspec(__nothrow) long double cbrtl(long double );
extern __declspec(__nothrow) float erff(float  );
__declspec(__nothrow) long double erfl(long double );
extern __declspec(__nothrow) float erfcf(float  );
__declspec(__nothrow) long double erfcl(long double );
extern __declspec(__nothrow) float expm1f(float  );
__declspec(__nothrow) long double expm1l(long double );
extern __declspec(__nothrow) float log1pf(float  );
__declspec(__nothrow) long double log1pl(long double );
extern __declspec(__nothrow) float hypotf(float  , float  );
__declspec(__nothrow) long double hypotl(long double , long double );
extern __declspec(__nothrow) float lgammaf(float  );
__declspec(__nothrow) long double lgammal(long double );
extern __declspec(__nothrow) float remainderf(float  , float  );
__declspec(__nothrow) long double remainderl(long double , long double );
extern __declspec(__nothrow) float rintf(float  );
__declspec(__nothrow) long double rintl(long double );






 
extern __declspec(__nothrow) double exp2(double  );  
extern __declspec(__nothrow) float exp2f(float  );
__declspec(__nothrow) long double exp2l(long double );
extern __declspec(__nothrow) double fdim(double  , double  );
extern __declspec(__nothrow) float fdimf(float  , float  );
__declspec(__nothrow) long double fdiml(long double , long double );
#line 769 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"
extern __declspec(__nothrow) double fma(double  , double  , double  );
extern __declspec(__nothrow) float fmaf(float  , float  , float  );
inline __declspec(__nothrow) long double fmal(long double __x, long double __y, long double __z)     { return (long double)fma((double)__x, (double)__y, (double)__z); }

extern __declspec(__nothrow) __pure double fmax(double  , double  );
extern __declspec(__nothrow) __pure float fmaxf(float  , float  );
__declspec(__nothrow) long double fmaxl(long double , long double );
extern __declspec(__nothrow) __pure double fmin(double  , double  );
extern __declspec(__nothrow) __pure float fminf(float  , float  );
__declspec(__nothrow) long double fminl(long double , long double );
extern __declspec(__nothrow) double log2(double  );  
extern __declspec(__nothrow) float log2f(float  );
__declspec(__nothrow) long double log2l(long double );
extern __declspec(__nothrow) long lrint(double  );
extern __declspec(__nothrow) long lrintf(float  );
inline __declspec(__nothrow) long lrintl(long double __x)     { return lrint((double)__x); }

extern __declspec(__nothrow) __int64 llrint(double  );
extern __declspec(__nothrow) __int64 llrintf(float  );
inline __declspec(__nothrow) __int64 llrintl(long double __x)     { return llrint((double)__x); }

extern __declspec(__nothrow) long lround(double  );
extern __declspec(__nothrow) long lroundf(float  );
inline __declspec(__nothrow) long lroundl(long double __x)     { return lround((double)__x); }

extern __declspec(__nothrow) __int64 llround(double  );
extern __declspec(__nothrow) __int64 llroundf(float  );
inline __declspec(__nothrow) __int64 llroundl(long double __x)     { return llround((double)__x); }

extern __declspec(__nothrow) __pure double nan(const char * );
extern __declspec(__nothrow) __pure float nanf(const char * );
inline __declspec(__nothrow) __pure long double nanl(const char *__t)     { return (long double)nan(__t); }
#line 808 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"
extern __declspec(__nothrow) __pure double nearbyint(double  );
extern __declspec(__nothrow) __pure float nearbyintf(float  );
__declspec(__nothrow) long double nearbyintl(long double );
extern  double remquo(double  , double  , int * );
extern  float remquof(float  , float  , int * );
inline long double remquol(long double __x, long double __y, int *__q)     { return (long double)remquo((double)__x, (double)__y, __q); }

extern __declspec(__nothrow) __pure double round(double  );
extern __declspec(__nothrow) __pure float roundf(float  );
__declspec(__nothrow) long double roundl(long double );
extern __declspec(__nothrow) double tgamma(double  );  
extern __declspec(__nothrow) float tgammaf(float  );
__declspec(__nothrow) long double tgammal(long double );
extern __declspec(__nothrow) __pure double trunc(double  );
extern __declspec(__nothrow) __pure float truncf(float  );
__declspec(__nothrow) long double truncl(long double );






#line 980 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"











#line 1182 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\math.h"



 

#line 5 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\42_COMM_Uart\\InterUart.H"
#line 4 "..\\42_COMM_Uart\\InterUart.H"




#line 22 "..\\42_COMM_Uart\\InterUart.H"

#line 33 "..\\42_COMM_Uart\\InterUart.H"






struct	INUART_COMMAND_BIT{
u16 PARAID:14;			
u16 CONTENT:1;			
u16 RWBIT:1;			
};
union	INUART_COMMAND{
u16 all;
struct	INUART_COMMAND_BIT	bit;
};

struct	DSPCONTROLWORD_BIT{
u16 WatchDogLock:1;			
u16 DisCharge:1;			
u16 PitchAngleSet:1;		
u16 MotorHeat:1;			
u16 Fan0On:1;				
u16 Fan1On:1;				
u16 rsvd6:1;				
u16 rsvd7:1;				
u16 MotorRunCtrl:1;			
u16 MotorRun:1;				
u16 MotorRunSet:1;			
u16 rsvd11:1;			    
u16 ErrReset:1;				
u16 RunMode:1;				
u16 CurrentMode:1;			
u16 Break:1;				
};
union	DSPCONTROLWORD{
u16 all;
struct	DSPCONTROLWORD_BIT	bit;
};

void InUart_Configuration(void);
extern u8 DSPReturnPCFlag; 
extern u8 InUartErrFlag; 
void Dsp_Set(void);
#line 6 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\18_FUNC_SDCard\\sdio_sdcard.h"
#line 4 "..\\18_FUNC_SDCard\\sdio_sdcard.h"




#line 32 "..\\18_FUNC_SDCard\\sdio_sdcard.h"








										 







typedef enum
{	 
	
	SD_CMD_CRC_FAIL                    = (1),  
	SD_DATA_CRC_FAIL                   = (2),  
	SD_CMD_RSP_TIMEOUT                 = (3),  
	SD_DATA_TIMEOUT                    = (4),  
	SD_TX_UNDERRUN                     = (5),  
	SD_RX_OVERRUN                      = (6),  
	SD_START_BIT_ERR                   = (7),  
	SD_CMD_OUT_OF_RANGE                = (8),  
	SD_ADDR_MISALIGNED                 = (9),  
	SD_BLOCK_LEN_ERR                   = (10),  
	SD_ERASE_SEQ_ERR                   = (11),  
	SD_BAD_ERASE_PARAM                 = (12),  
	SD_WRITE_PROT_VIOLATION            = (13),  
	SD_LOCK_UNLOCK_FAILED              = (14),  
	SD_COM_CRC_FAILED                  = (15),  
	SD_ILLEGAL_CMD                     = (16),  
	SD_CARD_ECC_FAILED                 = (17),  
	SD_CC_ERROR                        = (18),  
	SD_GENERAL_UNKNOWN_ERROR           = (19),  
	SD_STREAM_READ_UNDERRUN            = (20),  
	SD_STREAM_WRITE_OVERRUN            = (21),  
	SD_CID_CSD_OVERWRITE               = (22),  
	SD_WP_ERASE_SKIP                   = (23),  
	SD_CARD_ECC_DISABLED               = (24),  
	SD_ERASE_RESET                     = (25),  
	SD_AKE_SEQ_ERROR                   = (26),  
	SD_INVALID_VOLTRANGE               = (27),
	SD_ADDR_OUT_OF_RANGE               = (28),
	SD_SWITCH_ERROR                    = (29),
	SD_SDIO_DISABLED                   = (30),
	SD_SDIO_FUNCTION_BUSY              = (31),
	SD_SDIO_FUNCTION_FAILED            = (32),
	SD_SDIO_UNKNOWN_FUNCTION           = (33),
	
	SD_INTERNAL_ERROR, 
	SD_NOT_CONFIGURED,
	SD_REQUEST_PENDING, 
	SD_REQUEST_NOT_APPLICABLE, 
	SD_INVALID_PARAMETER,  
	SD_UNSUPPORTED_FEATURE,  
	SD_UNSUPPORTED_HW,  
	SD_ERROR,  
	SD_OK = 0 
} SD_Error;		  


typedef struct
{
	u8  CSDStruct;             
	u8  SysSpecVersion;        
	u8  Reserved1;             
	u8  TAAC;                  
	u8  NSAC;                  
	u8  MaxBusClkFrec;         
	u16 CardComdClasses;       
	u8  RdBlockLen;            
	u8  PartBlockRead;         
	u8  WrBlockMisalign;       
	u8  RdBlockMisalign;       
	u8  DSRImpl;               
	u8  Reserved2;             
	u32 DeviceSize;            
	u8  MaxRdCurrentVDDMin;    
	u8  MaxRdCurrentVDDMax;    
	u8  MaxWrCurrentVDDMin;    
	u8  MaxWrCurrentVDDMax;    
	u8  DeviceSizeMul;         
	u8  EraseGrSize;           
	u8  EraseGrMul;            
	u8  WrProtectGrSize;       
	u8  WrProtectGrEnable;     
	u8  ManDeflECC;            
	u8  WrSpeedFact;           
	u8  MaxWrBlockLen;         
	u8  WriteBlockPaPartial;   
	u8  Reserved3;             
	u8  ContentProtectAppli;   
	u8  FileFormatGrouop;      
	u8  CopyFlag;              
	u8  PermWrProtect;         
	u8  TempWrProtect;         
	u8  FileFormat;            
	u8  ECC;                   
	u8  CSD_CRC;               
	u8  Reserved4;             
} SD_CSD;   


typedef struct
{
	u8  ManufacturerID;        
	u16 OEM_AppliID;           
	u32 ProdName1;             
	u8  ProdName2;             
	u8  ProdRev;               
	u32 ProdSN;                
	u8  Reserved1;             
	u16 ManufactDate;          
	u8  CID_CRC;               
	u8  Reserved2;             
} SD_CID;	 



typedef enum
{
	SD_CARD_READY                  = ((uint32_t)0x00000001),
	SD_CARD_IDENTIFICATION         = ((uint32_t)0x00000002),
	SD_CARD_STANDBY                = ((uint32_t)0x00000003),
	SD_CARD_TRANSFER               = ((uint32_t)0x00000004),
	SD_CARD_SENDING                = ((uint32_t)0x00000005),
	SD_CARD_RECEIVING              = ((uint32_t)0x00000006),
	SD_CARD_PROGRAMMING            = ((uint32_t)0x00000007),
	SD_CARD_DISCONNECTED           = ((uint32_t)0x00000008),
	SD_CARD_ERROR                  = ((uint32_t)0x000000FF)
}SDCardState;


typedef struct
{
  SD_CSD SD_csd;
  SD_CID SD_cid;
  long long CardCapacity;  	
  u32 CardBlockSize; 		    
  u16 RCA;					        
  u8 CardType;				      
} SD_CardInfo;

extern SD_CardInfo SDCardInfo;


#line 217 "..\\18_FUNC_SDCard\\sdio_sdcard.h"




#line 228 "..\\18_FUNC_SDCard\\sdio_sdcard.h"




 
#line 241 "..\\18_FUNC_SDCard\\sdio_sdcard.h"




 
#line 257 "..\\18_FUNC_SDCard\\sdio_sdcard.h"
  			   

#line 267 "..\\18_FUNC_SDCard\\sdio_sdcard.h"









#line 296 "..\\18_FUNC_SDCard\\sdio_sdcard.h"















#line 322 "..\\18_FUNC_SDCard\\sdio_sdcard.h"








																	 




SD_Error SD_Init(void);
void SDIO_Clock_Set(u8 clkdiv);

SD_Error SD_PowerON(void);    
SD_Error SD_PowerOFF(void);
SD_Error SD_InitializeCards(void);
SD_Error SD_GetCardInfo(SD_CardInfo *cardinfo);		  
SD_Error SD_EnableWideBusOperation(u32 wmode);
SD_Error SD_SetDeviceMode(u32 mode);
SD_Error SD_SelectDeselect(u32 addr); 
SD_Error SD_SendStatus(uint32_t *pcardstatus);
SDCardState SD_GetState(void);
SD_Error SD_ReadBlock(u8 *buf,long long addr,u16 blksize);  
SD_Error SD_ReadMultiBlocks(u8 *buf,long long  addr,u16 blksize,u32 nblks);  
SD_Error SD_WriteBlock(u8 *buf,long long addr,  u16 blksize);	
SD_Error SD_WriteMultiBlocks(u8 *buf,long long addr,u16 blksize,u32 nblks);
SD_Error SD_ProcessIRQSrc(void);



void SD_DMA_Config(u32*mbuf,u32 bufsize,u32 dir);



void SD_Addr_Doto(void);

u8 SD_ReadDisk(u8*buf,u32 sector,u8 cnt); 	
u8 SD_WriteDisk(u8*buf,u32 sector,u8 cnt);	
void SD_Card_Init(void);					


void GEshihua(void);

void Get_SD_Status(unsigned char i);
void update_sdio_status(unsigned char i);
unsigned char New_SD_ReadBlock(u8 *buf, unsigned int addr, u16 blksize);







#line 7 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\18_FUNC_SDCard\\sdcard.h"
#line 4 "..\\18_FUNC_SDCard\\sdcard.h"


#line 12 "..\\18_FUNC_SDCard\\sdcard.h"












s16 SavePara1(u16 Mode);											
void SaveParaToSdCard(u32 StartAddr);								

u16 ReadStarsSdcardPara(u16 Mode);									
u16 ReadWindeySdcardPara(u16 Mode);									
u16 ReadUserSdcardPara(u16 Mode);

void ReNewValifyData_SdCard(void);

void Sd_CardReErrData_Int(void);									
u8 Sd_Judge_Flag(u8 *buf,u8 *buf1);									
void WriteErrRecorToSdCard(u16 *writedata,u16 length);				
void RecorddataAddr(u32 aidadders);									

void ReadErrRecordfromSdcard(void);									
void EraseErrRecordfromSdcard(void);								

void Sd_Card_Data_Handling(void); 



#line 8 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 9 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 10 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"
 
 
 




 
 



 













  


 








#line 46 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"


  
  typedef unsigned int size_t;










    



    typedef unsigned short wchar_t;  
#line 75 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"

typedef struct div_t { int quot, rem; } div_t;
    
typedef struct ldiv_t { long int quot, rem; } ldiv_t;
    

typedef struct lldiv_t { __int64 quot, rem; } lldiv_t;
    


#line 96 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"
   



 

   




 
#line 115 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"
   


 
extern __declspec(__nothrow) int __aeabi_MB_CUR_MAX(void);

   




 

   




 




extern __declspec(__nothrow) double atof(const char *  ) __attribute__((__nonnull__(1)));
   



 
extern __declspec(__nothrow) int atoi(const char *  ) __attribute__((__nonnull__(1)));
   



 
extern __declspec(__nothrow) long int atol(const char *  ) __attribute__((__nonnull__(1)));
   



 

extern __declspec(__nothrow) __int64 atoll(const char *  ) __attribute__((__nonnull__(1)));
   



 


extern __declspec(__nothrow) double strtod(const char * __restrict  , char ** __restrict  ) __attribute__((__nonnull__(1)));
   

















 

extern __declspec(__nothrow) float strtof(const char * __restrict  , char ** __restrict  ) __attribute__((__nonnull__(1)));
extern __declspec(__nothrow) long double strtold(const char * __restrict  , char ** __restrict  ) __attribute__((__nonnull__(1)));
   

 

extern __declspec(__nothrow) long int strtol(const char * __restrict  ,
                        char ** __restrict  , int  ) __attribute__((__nonnull__(1)));
   



























 
extern __declspec(__nothrow) unsigned long int strtoul(const char * __restrict  ,
                                       char ** __restrict  , int  ) __attribute__((__nonnull__(1)));
   


























 

 
extern __declspec(__nothrow) __int64 strtoll(const char * __restrict  ,
                               char ** __restrict  , int  ) __attribute__((__nonnull__(1)));
   




 
extern __declspec(__nothrow) unsigned __int64 strtoull(const char * __restrict  ,
                                         char ** __restrict  , int  ) __attribute__((__nonnull__(1)));
   



 

extern __declspec(__nothrow) int rand(void);
   







 
extern __declspec(__nothrow) void srand(unsigned int  );
   






 

struct _rand_state { int __x[57]; };
extern __declspec(__nothrow) int _rand_r(struct _rand_state *);
extern __declspec(__nothrow) void _srand_r(struct _rand_state *, unsigned int);
struct _ANSI_rand_state { int __x[1]; };
extern __declspec(__nothrow) int _ANSI_rand_r(struct _ANSI_rand_state *);
extern __declspec(__nothrow) void _ANSI_srand_r(struct _ANSI_rand_state *, unsigned int);
   


 

extern __declspec(__nothrow) void *calloc(size_t  , size_t  );
   



 
extern __declspec(__nothrow) void free(void *  );
   





 
extern __declspec(__nothrow) void *malloc(size_t  );
   



 
extern __declspec(__nothrow) void *realloc(void *  , size_t  );
   













 

extern __declspec(__nothrow) int posix_memalign(void **  , size_t  , size_t  );
   









 

typedef int (*__heapprt)(void *, char const *, ...);
extern __declspec(__nothrow) void __heapstats(int (*  )(void *  ,
                                           char const *  , ...),
                        void *  ) __attribute__((__nonnull__(1)));
   










 
extern __declspec(__nothrow) int __heapvalid(int (*  )(void *  ,
                                           char const *  , ...),
                       void *  , int  ) __attribute__((__nonnull__(1)));
   














 
extern __declspec(__nothrow) __declspec(__noreturn) void abort(void);
   







 

extern __declspec(__nothrow) int atexit(void (*  )(void)) __attribute__((__nonnull__(1)));
   




 
#line 415 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"


extern __declspec(__nothrow) __declspec(__noreturn) void exit(int  );
   












 

extern __declspec(__nothrow) __declspec(__noreturn) void _Exit(int  );
   







      

extern __declspec(__nothrow) char *getenv(const char *  ) __attribute__((__nonnull__(1)));
   









 

extern __declspec(__nothrow) int  system(const char *  );
   









 

extern  void *bsearch(const void *  , const void *  ,
              size_t  , size_t  ,
              int (*  )(const void *, const void *)) __attribute__((__nonnull__(1,2,5)));
   












 
#line 503 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"


extern  void qsort(void *  , size_t  , size_t  ,
           int (*  )(const void *, const void *)) __attribute__((__nonnull__(1,4)));
   









 

#line 532 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"

extern __declspec(__nothrow) __pure int abs(int  );
   



 

extern __declspec(__nothrow) __pure div_t div(int  , int  );
   









 
extern __declspec(__nothrow) __pure long int labs(long int  );
   



 




extern __declspec(__nothrow) __pure ldiv_t ldiv(long int  , long int  );
   











 







extern __declspec(__nothrow) __pure __int64 llabs(__int64  );
   



 




extern __declspec(__nothrow) __pure lldiv_t lldiv(__int64  , __int64  );
   











 
#line 613 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"



 
typedef struct __sdiv32by16 { int quot, rem; } __sdiv32by16;
typedef struct __udiv32by16 { unsigned int quot, rem; } __udiv32by16;
    
typedef struct __sdiv64by32 { int rem, quot; } __sdiv64by32;

__value_in_regs extern __declspec(__nothrow) __pure __sdiv32by16 __rt_sdiv32by16(
     int  ,
     short int  );
   

 
__value_in_regs extern __declspec(__nothrow) __pure __udiv32by16 __rt_udiv32by16(
     unsigned int  ,
     unsigned short  );
   

 
__value_in_regs extern __declspec(__nothrow) __pure __sdiv64by32 __rt_sdiv64by32(
     int  , unsigned int  ,
     int  );
   

 



 
extern __declspec(__nothrow) unsigned int __fp_status(unsigned int  , unsigned int  );
   







 























 
extern __declspec(__nothrow) int mblen(const char *  , size_t  );
   












 
extern __declspec(__nothrow) int mbtowc(wchar_t * __restrict  ,
                   const char * __restrict  , size_t  );
   















 
extern __declspec(__nothrow) int wctomb(char *  , wchar_t  );
   













 





 
extern __declspec(__nothrow) size_t mbstowcs(wchar_t * __restrict  ,
                      const char * __restrict  , size_t  ) __attribute__((__nonnull__(2)));
   














 
extern __declspec(__nothrow) size_t wcstombs(char * __restrict  ,
                      const wchar_t * __restrict  , size_t  ) __attribute__((__nonnull__(2)));
   














 

extern __declspec(__nothrow) void __use_realtime_heap(void);
extern __declspec(__nothrow) void __use_realtime_division(void);
extern __declspec(__nothrow) void __use_two_region_memory(void);
extern __declspec(__nothrow) void __use_no_heap(void);
extern __declspec(__nothrow) void __use_no_heap_region(void);

extern __declspec(__nothrow) char const *__C_library_version_string(void);
extern __declspec(__nothrow) int __C_library_version_number(void);











#line 867 "D:\\software\\Keil4\\ARM\\ARMCC\\bin\\..\\include\\stdlib.h"


 

#line 11 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\22_FUNC_Temperature\\CabinetTemp.h"





s16	GetCabinetTemp(u8 CabNum);

#line 12 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"


























  

 







 
#line 39 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"



 



 

 



 

typedef struct
{
  uint32_t I2C_ClockSpeed;          
 

  uint16_t I2C_Mode;                
 

  uint16_t I2C_DutyCycle;           
 

  uint16_t I2C_OwnAddress1;         
 

  uint16_t I2C_Ack;                 
 

  uint16_t I2C_AcknowledgedAddress; 
 
}I2C_InitTypeDef;

 




 






 

#line 95 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"


 



 







  



 







 



 







 



 







  



 

#line 169 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"


 



 







  



 







 



 







  



 







  



 

#line 239 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"



#line 249 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"


 



 



 

#line 268 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"



 

#line 287 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"



#line 301 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"


 



 





 








 
 

























 

 


 





























 

  
 


 
 

 







 

























 

    
 



 



 



























 

  
 

 


 
 


 






 

#line 507 "..\\50_STM32F4_Lib\\STM32F4xx_StdPeriph_Driver\\inc\\stm32f4xx_i2c.h"


 



 




 



 




 



 

 
  

 
void I2C_DeInit(I2C_TypeDef* I2Cx);

 
void I2C_Init(I2C_TypeDef* I2Cx, I2C_InitTypeDef* I2C_InitStruct);
void I2C_StructInit(I2C_InitTypeDef* I2C_InitStruct);
void I2C_Cmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_GenerateSTART(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_GenerateSTOP(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_Send7bitAddress(I2C_TypeDef* I2Cx, uint8_t Address, uint8_t I2C_Direction);
void I2C_AcknowledgeConfig(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_OwnAddress2Config(I2C_TypeDef* I2Cx, uint8_t Address);
void I2C_DualAddressCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_GeneralCallCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_SoftwareResetCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_StretchClockCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_FastModeDutyCycleConfig(I2C_TypeDef* I2Cx, uint16_t I2C_DutyCycle);
void I2C_NACKPositionConfig(I2C_TypeDef* I2Cx, uint16_t I2C_NACKPosition);
void I2C_SMBusAlertConfig(I2C_TypeDef* I2Cx, uint16_t I2C_SMBusAlert);
void I2C_ARPCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);

  
void I2C_SendData(I2C_TypeDef* I2Cx, uint8_t Data);
uint8_t I2C_ReceiveData(I2C_TypeDef* I2Cx);

  
void I2C_TransmitPEC(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_PECPositionConfig(I2C_TypeDef* I2Cx, uint16_t I2C_PECPosition);
void I2C_CalculatePEC(I2C_TypeDef* I2Cx, FunctionalState NewState);
uint8_t I2C_GetPEC(I2C_TypeDef* I2Cx);

 
void I2C_DMACmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_DMALastTransferCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);

 
uint16_t I2C_ReadRegister(I2C_TypeDef* I2Cx, uint8_t I2C_Register);
void I2C_ITConfig(I2C_TypeDef* I2Cx, uint16_t I2C_IT, FunctionalState NewState);




















































































 





 
ErrorStatus I2C_CheckEvent(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT);




 
uint32_t I2C_GetLastEvent(I2C_TypeDef* I2Cx);




 
FlagStatus I2C_GetFlagStatus(I2C_TypeDef* I2Cx, uint32_t I2C_FLAG);


void I2C_ClearFlag(I2C_TypeDef* I2Cx, uint32_t I2C_FLAG);
ITStatus I2C_GetITStatus(I2C_TypeDef* I2Cx, uint32_t I2C_IT);
void I2C_ClearITPendingBit(I2C_TypeDef* I2Cx, uint32_t I2C_IT);









  



  

 
#line 13 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\30_FUNC_Gyro\\iim42652.h"



#line 5 "..\\30_FUNC_Gyro\\iim42652.h"
#line 6 "..\\30_FUNC_Gyro\\iim42652.h"
#line 7 "..\\30_FUNC_Gyro\\iim42652.h"











#line 31 "..\\30_FUNC_Gyro\\iim42652.h"







#line 44 "..\\30_FUNC_Gyro\\iim42652.h"

#line 51 "..\\30_FUNC_Gyro\\iim42652.h"













#line 80 "..\\30_FUNC_Gyro\\iim42652.h"






#line 98 "..\\30_FUNC_Gyro\\iim42652.h"

#line 107 "..\\30_FUNC_Gyro\\iim42652.h"

#line 118 "..\\30_FUNC_Gyro\\iim42652.h"

#line 129 "..\\30_FUNC_Gyro\\iim42652.h"












typedef struct
{
	float x;
	float y;
	float z;
} iim42652_data;

uint8_t IIM42652_Init(void);
uint8_t IIM42652ReadID(void);

void IIM42652_SetUserConfig(void);
void IIM42652_WriteReg(u8 reg_add, u8 reg_dat);
void IIM42652_Delay(u16 outside, u16 inside);
void IIM42652_WriteRegBits(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
void IIM42652_IIMWriteReg(uint8_t reg_addr, uint8_t banknum, uint8_t modle);

void IIM42652_ReadData(u8 reg_add, unsigned char *Read, u8 num);

uint8_t IIM42652_SetRegisterBank(uint8_t banknum);
uint8_t IIM42652_SetAccel_Gyro_Temp_Mode(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);

uint8_t IIM42652_SetTMSFSyncEnable(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetTMSDeltaMode(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetDMPPowerSaveMode(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetDMPodr(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);

uint8_t IIM42652_SetGyroFSR(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetGyroODR(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetAccelFSR(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetAccelODR(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);

uint8_t IIM42652_SetGyroBW(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetAccelBW(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);

uint8_t IIM42652_SetWomXTh(uint8_t reg_addr, uint8_t banknum, uint8_t modle);
uint8_t IIM42652_SetWomYTh(uint8_t reg_addr, uint8_t banknum, uint8_t modle);
uint8_t IIM42652_SetWomZTh(uint8_t reg_addr, uint8_t banknum, uint8_t modle);

uint8_t IIM42652_SetWOMIntMode(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetWOMMode(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);
uint8_t IIM42652_SetSMDMode(uint8_t reg_addr, uint8_t banknum, uint8_t startbit, uint8_t length, uint8_t modle);

void IIM42652ReadAcc(iim42652_data *pAcc);

void IIM42652ReadGyro(iim42652_data *pGyro);

void IIM42652_ReturnTemp(short *Temperature);

extern iim42652_data acc_iim42652;
extern iim42652_data gyro_iim42652;
extern s16 gMPU6050_Temp;
#line 14 "..\\28_FUNC_TimeBase\\TaskScheduler.c"
#line 1 "..\\30_FUNC_Gyro\\mpu6050.h"



#line 5 "..\\30_FUNC_Gyro\\mpu6050.h"
#line 6 "..\\30_FUNC_Gyro\\mpu6050.h"





#line 17 "..\\30_FUNC_Gyro\\mpu6050.h"








#line 83 "..\\30_FUNC_Gyro\\mpu6050.h"




#line 93 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 138 "..\\30_FUNC_Gyro\\mpu6050.h"














#line 160 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 168 "..\\30_FUNC_Gyro\\mpu6050.h"









#line 184 "..\\30_FUNC_Gyro\\mpu6050.h"






#line 196 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 205 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 212 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 229 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 239 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 248 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 257 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 266 "..\\30_FUNC_Gyro\\mpu6050.h"













#line 287 "..\\30_FUNC_Gyro\\mpu6050.h"



#line 296 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 304 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 311 "..\\30_FUNC_Gyro\\mpu6050.h"





#line 322 "..\\30_FUNC_Gyro\\mpu6050.h"






#line 336 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 343 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 351 "..\\30_FUNC_Gyro\\mpu6050.h"

#line 360 "..\\30_FUNC_Gyro\\mpu6050.h"




























typedef struct 
{
	float x;
	float y;
	float z;
} mpu6050_data;

typedef struct
{
	int16_t disable_value_x;	
	int16_t disable_value_y;	
	int16_t disable_value_z;	
	
	int16_t enable_value_x;		
	int16_t enable_value_y;		
	int16_t enable_value_z;		
	
	int16_t selft_response_x;		
	int16_t selft_response_y;		
	int16_t selft_response_z;		
	u8      selft_result;		    
	
}mpu6050_seltest;







uint8_t MPU6050_Init(void);						

uint8_t MPU6050ReadID(void);					

void MPU6050ReadAcc(mpu6050_data *pAcc);		

void MPU6050ReadGyro(mpu6050_data *pGyro);		

void AccCalibration(void);						

void MPU6050ReadTemp(short *tempData);			

void MPU6050_ReturnTemp(short*Temperature);		

void lm_test(void);
void MPU6050_Handle(void);
void IIM42652_Handle(void);

uint8_t MPU6050Hardware_Selftest(void);



#line 15 "..\\28_FUNC_TimeBase\\TaskScheduler.c"

union DEFECT_FLAGH DefectFlagInH;				
union DEFECT_FLAGH DefectCodeH;					
union DEFECT_FLAGM DefectFlagInM;				
union DEFECT_FLAGM DefectCodeM;					

_Bool DO8_OverLoad_Flag = 0;
_Bool OverPosition = 0;						
_Bool TimeBase_3Secon_ForDO8 = 0;
_Bool TimeBase_5Secon_ForDO8 = 0;
_Bool TimeBase_3Secon_ForFan0Err = 0;
_Bool TimeBase_3Secon_ForFan1Err = 0;
_Bool I2C_Err_Flag = 0;

u16 GyroTime = 0;
u16 DefectCodeH_RstTimes = 10; 				
u16 DefectCodeH_RstCnt[16] = {0};			
u16 DefectCodeH_AutoRst_Delay = 2000; 		
u16 DefectCodeH_RstDelay[16] = {1000};		

u16 DefectCodeM_RstTimes = 10; 				
u16 DefectCodeM_RstCnt[16] = {0};			
u16 DefectCodeM_AutoRst_Delay = 2000;  		
u16 DefectCodeM_RstDelay[16] = {1000}; 		

u8 ChargeSaveFlag = 0;	
u16 Display_Cnt = 0;
u16 DO8_OverLoad_Cnt = 0;
s32 Angle_Old = 0x0;
s32 Angle = 0x0;
u64 ServerFault = 0;
s16 Pt100Temp[5] = {0};
u16 Pt100Channel = 0;
s16 Current_actual_value;
u16 DC_link_circuit_voltage;
s16 PcuEncoderActValue;
s16 PcuActVelocity;

extern s32 PosReg;
extern u8 InUartErrFlag;
extern s16 FastVol;
extern u16 DSPErrCode;
extern u16 ChargeRunEnable;
extern u16 SaveMode;
extern u8 Init_flag;
extern u8 Init_flag1;
extern u8 Init_flag2;
extern u8 Init_flag3;
extern u16 DSP_Status;
extern u16 CrcPassFlag;
extern u16 MotoOffLineFlag;
extern u8 InUart2ErrFlag;
extern u16 FlashValifyErr;
extern u16 VsetTemp;
extern u16 VfebTemp;
extern _Bool Fan0ErrFlag;
extern _Bool Fan1ErrFlag;
extern _Bool PWR1;
extern _Bool ENPO;
extern _Bool Reset;
extern _Bool ErrReset_Stars;
extern _Bool PitchAngleSet;
extern union DI_STATUS DIStatus;







 
void Task2(void)							
{
    if (SlowTimeBaseFlag.bit.SLOW)						
    {
        {
            static long Cvol_Total = 0;
            static u16 Cvol_Cnt=0;

            if(SysParaTable[198]. DATA)
            {
                Cvol_Total += FastVol;	 							
                Cvol_Cnt++;
                if (Cvol_Cnt == SysParaTable[198]. DATA)
                {
                    DC_link_circuit_voltage = Cvol_Total / Cvol_Cnt;
                    Cvol_Total = 0;
                    Cvol_Cnt = 0;
                }
                else if(Cvol_Cnt > SysParaTable[198]. DATA)
                {
                    Cvol_Cnt = 0;
                    Cvol_Total = 0;
                }
            }
            else													
            {
                DC_link_circuit_voltage = FastVol;
            }
        }
		
		{
			static s32 FilData = 0;
			static s32 FilTemp = 0;
			static s32 FilBuf = 0;
			s32 FilCnt = 5;

			FilCnt  = SysParaTable[199]. DATA; 
			FilTemp = (s32)((s16)VfebTemp);
			FilTemp = FilTemp + FilBuf - FilData;
			FilBuf  = FilTemp % FilCnt;
			FilTemp = FilTemp / FilCnt;
			FilData += FilTemp;

			PcuActVelocity = (s16)FilData;								
			SysParaTable[364]. DATA = PcuActVelocity;	
		}
		
		if (GyroTime ++< 9)
        {       	
			IIM42652_Handle();		
			
        }
        else
        {
            	GyroTime = 0;
        }
		
        SlowTimeBaseFlag.bit.SLOW=0;
    }

    ExUartOverHandel();												
    InUartOverHandel();												
    ChangePara();
}







 
void Task10ms(void)
{
    double DataBuf = 0;
    static s32 VOL_Sum0 = 0;
    static u16 AIX_Cnt0 = 0;
    static s32 VOL_Sum1 = 0;
    static u16 AIX_Cnt1 = 0;
	
    ADC_SoftwareStartConv(((ADC_TypeDef *) ((((uint32_t)0x40000000) + 0x00010000) + 0x2200)));

    VOL_Sum0 += ADC_ConvValue[9];
    AIX_Cnt0++;
    if (AIX_Cnt0 == 50)
    {
        if (SysParaTable[135]. DATA == 0)									
        {
            GPIO_WriteBit(((GPIO_TypeDef *) ((((uint32_t)0x40000000) + 0x00020000) + 0x0800)), ((uint16_t)0x0020), (BitAction)0);

            VOL_Sum0 = VOL_Sum0 / AIX_Cnt0;
            VOL_Sum0 = 28193 - VOL_Sum0 + (s16)SysParaTable[403]. DATA; 		
            VOL_Sum0 = VOL_Sum0 * (u16)SysParaTable[404]. DATA * 10 / 655215; 
        }
        else														
        {
            GPIO_WriteBit(((GPIO_TypeDef *) ((((uint32_t)0x40000000) + 0x00020000) + 0x0800)), ((uint16_t)0x0020), (BitAction)1);

            VOL_Sum0 = VOL_Sum0 / AIX_Cnt0;
            VOL_Sum0 = 28193 - VOL_Sum0 + (s16)SysParaTable[403]. DATA; 		
            VOL_Sum0 = VOL_Sum0 * (u16)SysParaTable[404]. DATA * 20 / 655215; 	
			if (VOL_Sum0 < 400)
			{
				VOL_Sum0 = 400;										
			}
        }

        SysParaTable[402]. DATA = VOL_Sum0;
        SysParaTable[64]. DATA = VOL_Sum0;
        VOL_Sum0 = 0;
        AIX_Cnt0 = 0;
    }

    VOL_Sum1 += ADC_ConvValue[8];
    AIX_Cnt1++;
    if (AIX_Cnt1 == 51)												
    {
        if (SysParaTable[136]. DATA == 0)									
        {
            GPIO_WriteBit(((GPIO_TypeDef *) ((((uint32_t)0x40000000) + 0x00020000) + 0x0400)), ((uint16_t)0x0001), (BitAction)0);

            VOL_Sum1 = VOL_Sum1 / AIX_Cnt1;
            VOL_Sum1 = 28193 - VOL_Sum1 + (s16)SysParaTable[942]. DATA; 			
            VOL_Sum1 = VOL_Sum1 * (u16)SysParaTable[943]. DATA * 10 / 655215; 	
			VOL_Sum1 = -VOL_Sum1;
        }
        else														
        {
            GPIO_WriteBit(((GPIO_TypeDef *) ((((uint32_t)0x40000000) + 0x00020000) + 0x0400)), ((uint16_t)0x0001), (BitAction)1);

            VOL_Sum1 = VOL_Sum1 / AIX_Cnt1;
            VOL_Sum1 = 28193 - VOL_Sum1 + (s16)SysParaTable[942]. DATA; 			
            VOL_Sum1 = VOL_Sum1 * (u16)SysParaTable[943]. DATA * 20 / 655215;
			VOL_Sum1 = -VOL_Sum1;
			if (VOL_Sum1 < 400)
			{
				VOL_Sum1 = 400;										
			}
        }

        SysParaTable[941]. DATA = VOL_Sum1;
        VOL_Sum1 = 0;
        AIX_Cnt1 = 0;
    }
	
	if (Pt100Channel < 4)
	{
		Pt100Channel ++;
	}
	else
	{
		Pt100Channel = 0;
	}
	
	Pt100Temp[Pt100Channel] = GetCabinetTemp(Pt100Channel);
	
	SysParaTable[14]. DATA=Pt100Temp[0];  								
	SysParaTable[15]. DATA=Pt100Temp[1];  								
	SysParaTable[16]. DATA=Pt100Temp[2];  								
	SysParaTable[930]. DATA=Pt100Temp[3];  								

	if (SysParaTable[187]. DATA)
	{
		DataBuf = (s32)((s16)MoutValue[3]);
		DataBuf *= SysParaTable[24]. DATA;
		DataBuf *= 10;
		DataBuf /= 0x6c00;
		if (DataBuf > 32767) 
		{
			DataBuf = 32767;
		}
		else if (DataBuf < -32767)
		{
			DataBuf = -32767;
		}
		{
			
			static s32 FilData = 0;
			static s32 FilTemp = 0;
			static s32 FilBuf = 0;
			s32 FilCnt = 0;

			FilCnt  = SysParaTable[187]. DATA; 
			FilTemp = DataBuf;

			FilTemp = FilTemp + FilBuf - FilData;
			FilBuf  = FilTemp % FilCnt;
			FilTemp = FilTemp / FilCnt;
			FilData += FilTemp;

			Current_actual_value = (s16)FilData;
		}
	}
	
	PcuEncoderActValue = PosReg;							
	SysParaTable[944]. DATA = PcuEncoderActValue;
	SysParaTable[945]. DATA = PcuEncoderActValue/100;

    Angle = PcuEncoderActValue;										

    {
        static u16 cnt = 0;
        cnt++;

        if (cnt > 20)													
        {
            if (((labs(Angle) / 100) >= SysParaTable[841]. DATA) && (SysParaTable[33]. DATA == 1))		
            {
                if ((SysParaTable[4]. DATA & 0x0004) == 0x0004)			
                {
					
					{	
						OverPosition = 1;
					}
                }
            }
            else
            {
                OverPosition = 0;
            }

            Angle_Old = Angle;
            cnt = 0;
        }

		if (Reset)
        {
            OverPosition = 0;											
        }
    }

	EraseErrRecord();													
}







 
void Read_DO8_State(void)
{
	if ((GPIO_ReadInputDataBit(((GPIO_TypeDef *) ((((uint32_t)0x40000000) + 0x00020000) + 0x0000)), ((uint16_t)0x0004))) && (DO8_OverLoad_Cnt < 100))			
	{													
		DO8_OverLoad_Cnt ++;
	}
	
	if (DO8_OverLoad_Cnt >= 20)								
	{														
		DO8_OverLoad_Flag = 1;
	}
	else
	{
		DO8_OverLoad_Flag = 0;
	}
	
	if (TimeBase_5Secon_ForDO8)
	{
		TimeBase_5Secon_ForDO8 = 0;
		DO8_OverLoad_Cnt = 0;
	}
}







 
void Task1(void)
{
	DI_DO_Pro();
	
	
	{
        Dsp_Set();			
    }
	
    ExUartDataProcess();
    InUartDataProcess();
	Read_DO8_State();
					
    if ((CommuType == 2) && Reset)
    {
        TxToPCCompleteFlag = 1;
    }
}









 
USERTASK_TypeDef  UserTaskArray[10];
void AddUserTask(void (*pUserTask)(), u16 UesrTaskLoopTime, u8 UesrTaskPriority)
{
    if (UesrTaskPriority >= 10) return;    					
    if (UesrTaskLoopTime == 0) return;                					
    if (UserTaskArray[UesrTaskPriority].TaskLoopTime != 0) return;    	

    UserTaskArray[UesrTaskPriority].TaskLoopTime  = UesrTaskLoopTime;
    UserTaskArray[UesrTaskPriority].TaskHand      = pUserTask;
    UserTaskArray[UesrTaskPriority].TaskStartFlag = 0;
    UserTaskArray[UesrTaskPriority].TaskTimeCnt   = 0;
}







 
void UserTaskSchedule(void)
{
    u8 i = 0;

    for (i = 0; i < 10; i++)
    {
        if (UserTaskArray[i].TaskLoopTime == 0) continue;  						
        UserTaskArray[i].TaskTimeCnt++;  										
        if (UserTaskArray[i].TaskTimeCnt == UserTaskArray[i].TaskLoopTime)		
        {
            UserTaskArray[i].TaskTimeCnt = 0;	  								
            UserTaskArray[i].TaskStartFlag = 1;	  								
        }
    }
}







 
void UserTaskPrecess(void)
{
    u8 i = 0;

    for (i = 0; i < 10; i++)
    {
        if (UserTaskArray[i].TaskStartFlag == 1)	
        {
            UserTaskArray[i].TaskStartFlag = 0;	    
            (*(UserTaskArray[i].TaskHand))();
        }
    }
}







 
void ReadDefectCodeL(void)
{
	SysParaTable[3]. DATA = DSPErrCode;				
}







 
void DefectCodeH_RstCnt_Default(void)
{
	DefectCodeH_RstCnt[0]  = DefectCodeH_RstTimes;	
	DefectCodeH_RstCnt[1]  = DefectCodeH_RstTimes;		
	DefectCodeH_RstCnt[2]  = DefectCodeH_RstTimes;	
	DefectCodeH_RstCnt[3]  = DefectCodeH_RstTimes;		
	DefectCodeH_RstCnt[4]  = DefectCodeH_RstTimes;		
	DefectCodeH_RstCnt[5]  = DefectCodeH_RstTimes;	
	DefectCodeH_RstCnt[6]  = DefectCodeH_RstTimes;		
	DefectCodeH_RstCnt[7]  = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[8]  = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[9]  = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[10] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[11] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[12] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[13] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[14] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[15] = DefectCodeH_RstTimes;
}







 
void ReadDefectCodeH(void)
{
	if (Init_flag == 0)
    {
		return;
    }
	
	DefectFlagInH.bit.RESERVE00 = 0;							
	
	DefectFlagInH.bit.CANOPENERR = 0;							
	
    if (PWR1)	
	{		
		DefectFlagInH.bit.BKPOWERLOWVOL = 0;					
		

		if ((DefectCodeH.bit.BKPOWERLOWVOL) && (DefectCodeH_RstCnt[2] > 0) &&(((~SysParaTable[260]. DATA) >> 2) & 0x0001))	
		{
			DefectCodeH.bit.BKPOWERLOWVOL = 0;
			DefectCodeH_RstCnt[2] --;
		}
	}
	else					
	{
		DefectFlagInH.bit.BKPOWERLOWVOL = 1;					
	}
	
    if (GPIO_ReadInputDataBit(((GPIO_TypeDef *) ((((uint32_t)0x40000000) + 0x00020000) + 0x0800)), ((uint16_t)0x0010)))				
	{
		DefectFlagInH.bit.POWER24VLOWVOL = 0;					
		
		if ((DefectCodeH.bit.POWER24VLOWVOL) && (DefectCodeH_RstCnt[3] > 0) &&(((~SysParaTable[260]. DATA) >> 3) & 0x0001))	
		{
			DefectCodeH.bit.POWER24VLOWVOL = 0;
			DefectCodeH_RstCnt[3] --;
		}
	}
	else					
	{
		DefectFlagInH.bit.POWER24VLOWVOL = 1;					
	}
	
	DefectFlagInH.bit.RESERVE04 = 0;							
	
	if ((s16)SysParaTable[11]. DATA >= SysParaTable[414]. DATA)
	{
		DefectFlagInH.bit.IGBTOVERTEMP11 = 1;					
	}
	else if ((s16)SysParaTable[11]. DATA < (SysParaTable[414]. DATA -10))
	{
		DefectFlagInH.bit.IGBTOVERTEMP11 = 0;
		
		
		if ((DefectCodeH.bit.IGBTOVERTEMP11) && (DefectCodeH_RstCnt[5] > 0) &&(((~SysParaTable[260]. DATA) >> 5) & 0x0001))	
		{
			DefectCodeH.bit.IGBTOVERTEMP11 = 0;
			DefectCodeH_RstCnt[5] --;
		}
	}

	if ((s16)SysParaTable[12]. DATA >= SysParaTable[418]. DATA && ((SysParaTable[419]. DATA & 0x1000) == 0))
	{
		DefectFlagInH.bit.MOTOOVERTEMP1 = 1;					
	}
	else if ((s16)SysParaTable[12]. DATA < (SysParaTable[418]. DATA -10))
	{
		DefectFlagInH.bit.MOTOOVERTEMP1 = 0;

		if ((DefectCodeH.bit.MOTOOVERTEMP1) && (DefectCodeH_RstCnt[6] > 0) &&(((~SysParaTable[260]. DATA) >> 6) & 0x0001))	
		{
			DefectCodeH.bit.MOTOOVERTEMP1 = 0;
			DefectCodeH_RstCnt[6] --;
		}
	}
	
	DefectFlagInH.bit.RESERVE07 = 0;							
	
	if (InUart2ErrFlag)
	{
		DefectFlagInH.bit.CHARGECOMMERR = 1; 					
	}
	else
	{
		DefectFlagInH.bit.CHARGECOMMERR = 0; 	

		if ((DefectCodeH.bit.CHARGECOMMERR) && (DefectCodeH_RstCnt[8] > 0) &&(((~SysParaTable[260]. DATA) >> 8) & 0x0001))	
		{
			DefectCodeH.bit.CHARGECOMMERR = 0;
			DefectCodeH_RstCnt[8] --;
		}		
	}

    DefectFlagInH.bit.RESERVE09 = 0;							

	DefectFlagInH.bit.RESERVE10 = 0;							

    if((s16)SysParaTable[766]. DATA >= SysParaTable[842]. DATA)
    {
        DefectFlagInH.bit.DC24VOVERTEMP = 1;					
    }
    else if((s16)SysParaTable[766]. DATA < (SysParaTable[842]. DATA - 10))
    {
        DefectFlagInH.bit.DC24VOVERTEMP = 0;
		
		if ((DefectCodeH.bit.DC24VOVERTEMP) && (DefectCodeH_RstCnt[11] > 0) &&(((~SysParaTable[260]. DATA) >> 11) & 0x0001))	
		{
			DefectCodeH.bit.DC24VOVERTEMP = 0;
			DefectCodeH_RstCnt[11] --;
		}
    }

	if (Fan1ErrFlag)
	{
		DefectFlagInH.bit.FAN1ERR = 1;							
	}
	else
	{
		DefectFlagInH.bit.FAN1ERR = 0;	
		
		if ((DefectCodeH.bit.FAN1ERR) && (DefectCodeH_RstCnt[12] > 0) &&(((~SysParaTable[260]. DATA) >> 12) & 0x0001))	
		{
			DefectCodeH.bit.FAN1ERR = 0;
			DefectCodeH_RstCnt[12] --;
		}
	}

	if (Fan0ErrFlag)
	{
		DefectFlagInH.bit.FAN0ERR = 1;							
	}
	else
	{
		DefectFlagInH.bit.FAN0ERR = 0;
		
		if ((DefectCodeH.bit.FAN0ERR) && (DefectCodeH_RstCnt[13] > 0) &&(((~SysParaTable[260]. DATA) >> 13) & 0x0001))	
		{
			DefectCodeH.bit.FAN0ERR = 0;
			DefectCodeH_RstCnt[13] --;
		}
	}
	
	DefectFlagInH.bit.RESERVE14 = 0;							
	
	DefectFlagInH.bit.RESERVE15 = 0;							
	
    DefectCodeH.all |= (DefectFlagInH.all & (~SysParaTable[263]. DATA));										

	if (Reset)
    {
        DefectCodeH.all &= ((DefectFlagInH.all & ~SysParaTable[263]. DATA) | (SysParaTable[260]. DATA));	

		DefectCodeH_RstCnt_Default();																		
    }

    DefectCodeH.all &= ((DefectFlagInH.all & ~SysParaTable[263]. DATA) | (~SysParaTable[260]. DATA)); 	

    SysParaTable[264]. DATA = DefectCodeH.all;
}








 
void DefectCodeM_RstCnt_Default(void)
{
	DefectCodeM_RstCnt[1]  = DefectCodeM_RstTimes;
	DefectCodeM_RstCnt[2]  = 0;					
}







 
void ReadDefectCodeM(void)
{
    if (Init_flag == 0)
    {
        return;
    }
	
















	
	if (OverPosition)
    {
        DefectFlagInM.bit.OVERPOSITION = 1;				 		
        DefectCodeM_RstDelay[1] = DefectCodeM_AutoRst_Delay;    
    }
    else
    {
		DefectFlagInM.bit.OVERPOSITION = 0;
		
        if ((Reset == 0) && (DefectCodeM_RstDelay[1] == 0)) 
        {
			
			if ((DefectCodeM.bit.OVERPOSITION) && (DefectCodeM_RstCnt[1] > 0) && (((~SysParaTable[849]. DATA) >> 1) & 0x0001))
			{
				DefectCodeM.bit.OVERPOSITION = 0;
				DefectCodeM_RstCnt[1] --;
			}
        }
		else if (Reset) 
		{
			DefectCodeM.bit.OVERPOSITION = 0;	
		}
    }

    if (DefectCodeM_RstDelay[1])   
    {
        DefectCodeM_RstDelay[1] --;
    }
	















	
	if (((SysParaTable[905]. DATA != 0x55aa) || (SysParaTable[904]. DATA != 0x55aa)) ||
		((SysParaTable[907]. DATA != 0x55aa) || (SysParaTable[906]. DATA != 0x55aa)))
    {
        DefectFlagInM.bit.FLASHVALIFYERR = 1;					
        DefectCodeM_RstDelay[2] = DefectCodeM_AutoRst_Delay;    
    }
    else
    {
		DefectFlagInM.bit.FLASHVALIFYERR = 0;
		
        if ((Reset == 0) && (DefectCodeM_RstDelay[2] == 0)) 
        {
			
			if ((DefectCodeM.bit.FLASHVALIFYERR) && (DefectCodeM_RstCnt[2] > 0) && (((~SysParaTable[849]. DATA) >> 2) & 0x0001))
			{
				DefectCodeM.bit.FLASHVALIFYERR = 0;
				DefectCodeM_RstCnt[2] --;
			}
        }
		else if (Reset) 
		{
			DefectCodeM.bit.FLASHVALIFYERR = 0;	
		}
    }

    if (DefectCodeM_RstDelay[2])   
    {
        DefectCodeM_RstDelay[2] --;
    }

    DefectCodeM.all |= (DefectFlagInM.all & (~SysParaTable[848]. DATA));										

	if (Reset)
    {
        DefectCodeM.all &= ((DefectFlagInM.all & ~SysParaTable[848]. DATA) | (SysParaTable[849]. DATA));	
		
		DefectCodeM_RstCnt_Default();																		
	}

    DefectCodeM.all &= ((DefectFlagInM.all & ~SysParaTable[848]. DATA) | (~SysParaTable[849]. DATA)); 	

    SysParaTable[847]. DATA = DefectCodeM.all;
}














































 
