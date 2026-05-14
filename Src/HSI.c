#include <stdint.h>

#define GPIOA_BASE_ADDR     0x40020000
#define RCC_BASE_ADDR       0x40023800

int main(void)
{
    /* Enable clock for GPIOA */

    uint32_t *pClkCtrlReg = (uint32_t *)(RCC_BASE_ADDR + 0x30);

    *pClkCtrlReg |= (1 << 0);



    /* Configure PA8 as Alternate Function mode */

    uint32_t *pGPIOAModeReg = (uint32_t *)(GPIOA_BASE_ADDR + 0x00);

    /* Clear bits 17:16 */
    *pGPIOAModeReg &= ~(3 << 16);

    /* Set 10 for alternate function mode */
    *pGPIOAModeReg |= (2 << 16);



    /* Configure AF0 for PA8 (MCO1) */

    uint32_t *pGPIOAAltFunHighReg =
                    (uint32_t *)(GPIOA_BASE_ADDR + 0x24);

    /* Clear bits 3:0 */
    *pGPIOAAltFunHighReg &= ~(0xF << 0);



    /* Select HSI as MCO1 source */

    uint32_t *pClkConfigReg =
                    (uint32_t *)(RCC_BASE_ADDR + 0x08);

    /* Clear MCO1 bits 22:21 */
    *pClkConfigReg &= ~(3 << 21);

    /*
       00 = HSI selected
    */



    /* Optional: Set MCO1 prescaler to divide by 2 */

    *pClkConfigReg &= ~(7 << 24);

    *pClkConfigReg |= (4 << 24);



    while(1);

}
