#include <stdint.h>

#define GPIOA_BASE_ADDR     0x40020000
#define RCC_BASE_ADDR       0x40023800

int main(void)
{
    /* Enable GPIOA clock */

    uint32_t *pClkCtrlReg =
                (uint32_t *)(RCC_BASE_ADDR + 0x30);

    *pClkCtrlReg |= (1 << 0);



    /* Enable HSE clock */

    uint32_t *pClkCtrlRegHSE =
                (uint32_t *)(RCC_BASE_ADDR + 0x00);

    *pClkCtrlRegHSE |= (1 << 16);



    /* Wait until HSE becomes ready */

    while( !(*pClkCtrlRegHSE & (1 << 17)) );



    /* Configure PA8 as Alternate Function mode */

    uint32_t *pGPIOAModeReg =
                (uint32_t *)(GPIOA_BASE_ADDR + 0x00);

    *pGPIOAModeReg &= ~(3 << 16);

    *pGPIOAModeReg |= (2 << 16);



    /* Configure AF0 for PA8 */

    uint32_t *pGPIOAAltFunHighReg =
                (uint32_t *)(GPIOA_BASE_ADDR + 0x24);

    *pGPIOAAltFunHighReg &= ~(0xF << 0);



    /* Select HSE as MCO1 source */

    uint32_t *pClkConfigReg =
                (uint32_t *)(RCC_BASE_ADDR + 0x08);

    /* Clear bits 22:21 */
    *pClkConfigReg &= ~(3 << 21);

    /* Set 10 = HSE */
    *pClkConfigReg |= (2 << 21);



    /* Optional MCO1 prescaler divide by 2 */

    *pClkConfigReg &= ~(7 << 24);

    *pClkConfigReg |= (4 << 24);



    while(1);

}
