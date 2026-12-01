/*
 * Copyright (c) 2021 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*******************************************************************************************************************//**
 * @addtogroup CTSU
 * @{
 **********************************************************************************************************************/

#ifndef R_CTSU_H
#define R_CTSU_H

#include "platform.h"
#ifdef QE_TOUCH_CONFIGURATION
 #include "qe_touch_define.h"
#endif
#include "r_ctsu_config.h"
#include "r_ctsu_api.h"

#ifdef QE_TOUCH_CONFIGURATION
 #if (CTSU_CFG_AUTO_JUDGE_ENABLE == 1)
  #if (QE_TOUCH_VERSION < 0x0400)
   #error "Error! For Autojudge measurement with CTSU SIS v2.00 or later, please use QE V4.0.0 or later."
  #endif
 #endif
#endif

#ifdef QE_TOUCH_CONFIGURATION
 #if (CTSU_CFG_SMS_SUPPORT_ENABLE == 1)
  #if (QE_TOUCH_VERSION < 0x0400)
   #error "Error! For measurements using SMS with CTSU SIS v2.00 or later, please use QE V4.0.0 or later."
  #endif
 #endif
#endif

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#if (defined(BSP_MCU_GROUP_RL78G16))
 #define BSP_FEATURE_CTSU_VERSION            (1) ///< CTSU IP version
#else
 #define BSP_FEATURE_CTSU_VERSION            (2) ///< CTSU IP version
#endif

#if  (defined(BSP_MCU_GROUP_RL78G16))
 #define BSP_FEATURE_CTSU_CORRECTION_TYPE    (1)
 #define BSP_FEATURE_CTSU_HAS_TRMR           (1)
#endif

#if (BSP_FEATURE_CTSU_VERSION == 2)
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)
  #if defined(BSP_MCU_GROUP_RL78F25) || defined(BSP_MCU_GROUP_RL78F22)
   #define BSP_FEATURE_CTSU_SUCLK_MAX_MHZ        (38)
  #elif defined(BSP_MCU_GROUP_RL78G23) || defined(BSP_MCU_GROUP_RL78G22) || defined(BSP_MCU_GROUP_RL78L23)
   #if (CTSU_CFG_LOW_VOLTAGE_MODE == 0)
    #define BSP_FEATURE_CTSU_SUCLK_MAX_MHZ       (30)
   #else
    #define BSP_FEATURE_CTSU_SUCLK_LV_MAX_MHZ    (30)
   #endif
  #endif
 #endif
#endif

/* For parts with CTSUCHAC2/3/4 and CTSUTRC2/3/4 registers (more than 16 TS pins) */
#if (BSP_FEATURE_CTSU_VERSION == 2)
 #if (defined(BSP_MCU_GROUP_RL78F25))
  #define BSP_FEATURE_CTSU_CTSUCHAC_REGISTER_COUNT         (4) /* TS00 - TS31 */
  #define BSP_FEATURE_CTSU_CTSUCHTRC_REGISTER_COUNT        (4)
 #elif (defined(BSP_MCU_GROUP_RL78F22))
  #define BSP_FEATURE_CTSU_CTSUCHAC_REGISTER_COUNT         (2) /* TS00 - TS15 */
  #define BSP_FEATURE_CTSU_CTSUCHTRC_REGISTER_COUNT        (2)
 #else
  #define BSP_FEATURE_CTSU_CTSUCHAC_REGISTER_COUNT         (5) /* TS00 - TS39 */
  #define BSP_FEATURE_CTSU_CTSUCHTRC_REGISTER_COUNT        (5)
 #endif
#endif
#if (BSP_FEATURE_CTSU_VERSION == 1)
 #define BSP_FEATURE_CTSU_CTSUCHAC_REGISTER_COUNT          (2)
 #define BSP_FEATURE_CTSU_CTSUCHTRC_REGISTER_COUNT         (2)
#endif

#if (BSP_FEATURE_CTSU_VERSION == 2)
 #define CTSU_CORRECTION_POINT_NUM                         (12) ///< number of correction table
 #define CTSU_CORRCFC_POINT_NUM                            (5)  ///< number of CFC correction table
#endif

#define CTSU_VALUE_MAJORITY_MODE                           (0x01)
#define CTSU_JUDGEMENT_MAJORITY_MODE                       (0x02)

#ifndef CTSU_CFG_MAJORITY_MODE
 #define CTSU_CFG_MAJORITY_MODE                            (CTSU_VALUE_MAJORITY_MODE)
#endif
#if (BSP_FEATURE_CTSU_VERSION == 2)
 #if (CTSU_CFG_MAJORITY_MODE & CTSU_JUDGEMENT_MAJORITY_MODE)

  #define CTSU_MAJORITY_MODE_ELEMENTS                      (CTSU_CFG_NUM_SUMULTI)
 #else
  #define CTSU_MAJORITY_MODE_ELEMENTS                      (1)
 #endif
#endif
#if (BSP_FEATURE_CTSU_VERSION == 1)
  #define CTSU_MAJORITY_MODE_ELEMENTS                      (1)
#endif

#if (BSP_FEATURE_CTSU_VERSION == 2)
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)

/* LDO output voltage diagnosis macro */
  #define CTSU_DIAG_INTERNAL_VOLT_TOL_PCT                   (6)  // Internal reference voltage tolerance [%]
  #define CTSU_DIAG_TSCAP_VOLT_TOL_MAX_PCT                  (5)  // Maximum voltage tolerance for TSCAP [%]
  #define CTSU_DIAG_TSCAP_VOLT_TOL_MIN_PCT                  (6)  // Minimum voltage tolerance for TSCAP [%]

  #if (CTSU_CFG_LOW_VOLTAGE_MODE == 0)
   #define CTSU_DIAG_ADC_OFFSET_ERR_12B                     (8)  // ADC offset error (ADC 12-bit) (NM mode)
  #else
   #define CTSU_DIAG_ADC_OFFSET_ERR_12B                     (11) // ADC offset error (ADC 12-bit) (LV mode)
  #endif

  #define CTSU_DIAG_ADC_ABS_ACC_ERR_12B                     (13) // ADC absolute accuracy error (ADC 12-bit) (NM/LV mode)

  #define CTSU_DIAG_ADC_OFFSET_ERR_10B                      (6)  // ADC offset error (ADC 10-bit) (NM/LV mode)
  #define CTSU_DIAG_ADC_ABS_ACC_ERR_10B                     (7)  // ADC absolute accuracy error (ADC 10-bit) (LV mode)

  #define CTSU_DIAG_OUTPUT_VOLTAGE_SELF_TEST_MARGIN_PCT     (5)  // Self test margin for output voltage diagnosis [%]

/* Load resistance diagnosis macro */
  #define CTSU_DIAG_LOAD_RESISTANCE_SPEC_MARGIN_PCT         (23) // Margin to specification for load resistance diagnosis [%]
  #define CTSU_DIAG_LOAD_RESISTANCE_SELF_TEST_MARGIN_PCT    (5)  // Self test margin for load resistance diagnosis [%]
  #define CTSU_DIAG_IDLE_CURRENT_SPEC_MARGIN_PCT            (23) // Margin to specification for idle current diagnosis [%]
  #define CTSU_DIAG_IDLE_CURRENT_SELF_TEST_MARGIN_PCT       (25) // Self test margin for idle current diagnosis [%]

/* Current source diagnosis macro */
  #define CTSU_DIAG_MEASUREMENT_ERROR_RATE                  (2U) // Error rate (%) for difference judgment

/* SENSCLK gain macro */
  #define CTSU_DIAG_SENSCLK_GAIN_SELF_TEST_MARGIN_PCT       (5)  // Self test margin for sensclk gain diagnosis [%]

/* SUCLK gain macro */
  #define CTSU_DIAG_SUCLK_GAIN_SELF_TEST_MARGIN_PCT         (5)  // Self test margin for suclk gain diagnosis [%]

/* SUCLK clock recovery macro */
  #define CTSU_DIAG_CLOCK_RECOVERY_SELF_TEST_MARGIN_PCT     (5)  // Self test margin for clock recovery diagnosis [%]

 #endif
#endif

#if (BSP_FEATURE_CTSU_VERSION == 1)
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)
  #define CTSU_DIAG_INTERNAL_VOLT_TOL_PCT                 (10)  // Internal reference voltage tolerance [%]
  #define CTSU_DIAG_TSCAP_VOLT_TOL_MAX_PCT                (5)   // Maximum voltage tolerance for TSCAP [%]
  #define CTSU_DIAG_TSCAP_VOLT_TOL_MIN_PCT                (6)   // Minimum voltage tolerance for TSCAP [%]
  #define CTSU_DIAG_OUTPUT_VOLTAGE_SELF_TEST_MARGIN_PCT   (5)   // Self test margin for output voltage diagnosis [%]
  #define CTSU_DIAG_SSCG_SELF_TEST_MARGIN_PCT             (5)   // Self-test margin for SSCG diagnosis [%]
  #define CTSU_DIAG_CCO_LOW_SELF_TEST_MARGIN_PCT          (5)   // Margin to specification for CCO MIN diagnosis [%]
  #define CTSU_DIAG_CCO_HIGH_MARGIN_PCT                   (2)   // CCO high threshold adjustment
  #define CTSU_DIAG_CCO_HIGH_SELF_TEST_MARGIN_PCT         (5)   // Self-test margin for SSCG diagnosis[%]
  #define CTSU_DIAG_DAC_MEASUREMENT_MINIMUM_ERROR_RATE    (20)  // Difference judgment minimum error rate for DAC diagnosis [%]
  #define CTSU_DIAG_DAC_MEASUREMENT_MAXIMUM_ERROR_RATE    (150) // Difference judgment maximum error rate for DAC diagnosis [%]
  #define CTSU_DIAG_ADC_MEASUREMENT_ERROR                 (CTSU_DIAG_ADC_ABS_ACC_ERR_10B)
  #define CTSU_DIAG_ADC_OFFSET_ERR_10B                    (2)   // ADC offset error (ADC 10-bit) (NM mode)
  #define CTSU_DIAG_ADC_ABS_ACC_ERR_10B                   (4)   // ADC absolute accuracy error (ADC 10-bit) (NM/LV mode)

 #endif
#endif

#if (BSP_FEATURE_CTSU_VERSION == 1)

/* =========================================================================================================================== */
/* ================                                          R_CTSU1                                          ================ */
/* =========================================================================================================================== */

/* ========================================================  CTSUCR0 ========================================================= */
 #define CTSUCR0_IOC_Pos         (3U)      /*!< CTSUIOC (Bit 3)                                        */
 #define CTSUCR0_IOC_Msk         (0x8U)    /*!< CTSUIOC (Bitfield-Mask: 0x01)                          */
/* ========================================================  CTSUCR1 ========================================================= */
 #define CTSUCR1_PON_Pos         (0U)      /*!< CTSUPON (Bit 0)                                        */
 #define CTSUCR1_PON_Msk         (0x1U)    /*!< CTSUPON (Bitfield-Mask: 0x01)                          */
 #define CTSUCR1_CSW_Pos         (1U)      /*!< CTSUCSW (Bit 1)                                        */
 #define CTSUCR1_CSW_Msk         (0x2U)    /*!< CTSUCSW (Bitfield-Mask: 0x01)                          */
 #define CTSUCR1_ATUNE1_Pos      (3U)      /*!< CTSUATUNE1 (Bit 3)                                     */
 #define CTSUCR1_ATUNE1_Msk      (0x8U)    /*!< CTSUATUNE1 (Bitfield-Mask: 0x01)                       */
 #define CTSUCR1_MD0_Pos         (6U)      /*!< CTSUMD0 (Bit 6)                                        */
 #define CTSUCR1_MD0_Msk         (0x40U)   /*!< CTSUMD0 (Bitfield-Mask: 0x01)                          */
 #define CTSUCR1_MD1_Pos         (7U)      /*!< CTSUMD1 (Bit 7)                                        */
 #define CTSUCR1_MD1_Msk         (0x80U)   /*!< CTSUMD1 (Bitfield-Mask: 0x01)                          */
/* ========================================================  CTSUMCH0 ======================================================== */
 #define CTSUMCH_MCH0_Pos        (0U)      /*!< CTSUMCH0 (Bit 0)                                       */
 #define CTSUMCH_MCH0_Msk        (0x1FU)   /*!< CTSUMCH0 (Bitfield-Mask: 0x1F)                         */
/* ========================================================  CTSUMCH1 ======================================================== */
 #define CTSUMCH_MCH1_Pos        (0U)      /*!< CTSUMCH1 (Bit 0)                                       */
 #define CTSUMCH_MCH1_Msk        (0x1FU)   /*!< CTSUMCH1 (Bitfield-Mask: 0x1F)                         */
/* ========================================================  CTSUSO0  ======================================================== */
 #define CTSUSO_SO_Pos           (0U)      /*!< SO       (Bit 0)                                       */
 #define CTSUSO_SO_Msk           (0x3ffU)  /*!< SO       (Bitfield-Mask: 0x3ff)                        */
/* ========================================================  CTSUSO1  ======================================================== */
 #define CTSUSO1_SDPA_Pos        (8U)      /*!< CTSUSDPA (Bit 8)                                       */
 #define CTSUSO1_SDPA_Msk        (0x1f00U) /*!< CTSUSDPA (Bitfield-Mask: 0x1f)                         */
 #define CTSUSO1_ICOG_Pos        (13U)     /*!< CTSUICOG (Bit 13)                                      */
 #define CTSUSO1_ICOG_Msk        (0x6000U) /*!< CTSUICOG (Bitfield-Mask: 0x03)                         */
/* ========================================================  CTSUERRS ======================================================== */
 #define CTSUERRS_SPMD0_Pos      (0U)      /*!< CTSUTSOD (Bit 0)                                       */
 #define CTSUERRS_SPMD0_Msk      (0x1U)    /*!< CTSUTSOD (Bitfield-Mask: 0x01)                         */
 #define CTSUERRS_SPMD1_Pos      (1U)      /*!< CTSUTSOD (Bit 1)                                       */
 #define CTSUERRS_SPMD1_Msk      (0x2U)    /*!< CTSUTSOD (Bitfield-Mask: 0x01)                         */
 #define CTSUERRS_TSOD_Pos       (2U)      /*!< CTSUTSOD (Bit 2)                                       */
 #define CTSUERRS_TSOD_Msk       (0x4U)    /*!< CTSUTSOD (Bitfield-Mask: 0x01)                         */
 #define CTSUERRS_DRV_Pos        (3U)      /*!< CTSUDRV (BIT 3)                                        */
 #define CTSUERRS_DRV_Msk        (0x8U)    /*!< CTSUDRV (Bitfield-Mask: 0x01)                          */
 #define CTSUERRS_CLKSEL1_Pos    (6U)      /*!< CTSUCLKSEL1 (Bit 6)                                    */
 #define CTSUERRS_CLKSEL1_Msk    (0x40U)   /*!< CTSUCLKSEL1 (Bitfield-Mask: 0x01)                      */
 #define CTSUERRS_TSOC_Pos       (7U)      /*!< CTSUTSOD (Bit 7)                                       */
 #define CTSUERRS_TSOC_Msk       (0x80U)   /*!< CTSUTSOD (Bitfield-Mask: 0x01)                         */
 #define CTSUERRS_R01EN_Pos      (8U)      /*!< CTSUTR01EN (Bit 8)                                     */
 #define CTSUERRS_R01EN_Msk      (0x100U)  /*!< CTSUTR01EN (Bitfield-Mask: 0x01)                       */
 #define CTSUERRS_R02EN_Pos      (9U)      /*!< CTSUTR02EN (Bit 9)                                     */
 #define CTSUERRS_R02EN_Msk      (0x200U)  /*!< CTSUTR02EN (Bitfield-Mask: 0x01)                       */
 #define CTSUERRS_R03EN_Pos      (10U)     /*!< CTSUTR03EN (Bit 10)                                    */
 #define CTSUERRS_R03EN_Msk      (0x400U)  /*!< CTSUTR03EN (Bitfield-Mask: 0x01)                       */
 #define CTSUERRS_ALMES_Pos      (13U)     /*!< CTSUALMES (Bit 13)                                     */
 #define CTSUERRS_ALMES_Msk      (0x2000U) /*!< CTSUALMES (Bitfield-Mask: 0x01)                        */
 #define CTSUERRS_ICOMP_Pos      (15U)     /*!< CTSUICOMP (Bit 15)                                     */
 #define CTSUERRS_ICOMP_Msk      (0x8000U) /*!< CTSUICOMP (Bitfield-Mask: 0x01)                        */
#endif

#if (BSP_FEATURE_CTSU_VERSION == 2)

/* =========================================================================================================================== */
/* ================                                          R_CTSU2                                          ================ */
/* =========================================================================================================================== */

/* ======================================================  CTSUCRAL     ======================================================= */
 #define CTSUCRA_STRT_Pos       (0U)      /*!< STRT       (Bit 0)                                     */
 #define CTSUCRA_STRT_Msk       (0x1U)    /*!< STRT       (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_CAP_Pos        (1U)      /*!< CAP        (Bit 1)                                     */
 #define CTSUCRA_CAP_Msk        (0x2U)    /*!< CAP        (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_SNZ_Pos        (2U)      /*!< SNZ        (Bit 2)                                     */
 #define CTSUCRA_SNZ_Msk        (0x4U)    /*!< SNZ        (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_INIT_Pos       (4U)      /*!< INIT       (Bit 4)                                     */
 #define CTSUCRA_INIT_Msk       (0x10U)   /*!< INIT       (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_PUMPON_Pos     (5U)      /*!< PUMPON     (Bit 5)                                     */
 #define CTSUCRA_PUMPON_Msk     (0x20U)   /*!< PUMPON     (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_TXVSEL_Pos     (6U)      /*!< TXVSEL     (Bit 6)                                     */
 #define CTSUCRA_TXVSEL_Msk     (0xc0U)   /*!< TXVSEL     (Bitfield-Mask: 0x03)                       */
 #define CTSUCRA_PON_Pos        (8U)      /*!< PON        (Bit 8)                                     */
 #define CTSUCRA_PON_Msk        (0x100U)  /*!< PON        (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_CSW_Pos        (9U)      /*!< CSW        (Bit 9)                                     */
 #define CTSUCRA_CSW_Msk        (0x200U)  /*!< CSW        (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_ATUNE0_Pos     (10U)     /*!< ATUNE0     (Bit 10)                                    */
 #define CTSUCRA_ATUNE0_Msk     (0x400U)  /*!< ATUNE0     (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_ATUNE1_Pos     (11U)     /*!< ATUNE1     (Bit 11)                                    */
 #define CTSUCRA_ATUNE1_Msk     (0x800U)  /*!< ATUNE1     (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_CLK_Pos        (12U)     /*!< CLK        (Bit 12)                                    */
 #define CTSUCRA_CLK_Msk        (0x3000U) /*!< CLK        (Bitfield-Mask: 0x03)                       */
 #define CTSUCRA_MD0_Pos        (14U)     /*!< MD0        (Bit 14)                                    */
 #define CTSUCRA_MD0_Msk        (0x4000U) /*!< MD0        (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_MD1_Pos        (15U)     /*!< MD1        (Bit 15)                                    */
 #define CTSUCRA_MD1_Msk        (0x8000U) /*!< MD1        (Bitfield-Mask: 0x01)                       */
/* ======================================================  CTSUCRAH     ======================================================= */
 #define CTSUCRA_MD2_Pos        (0U)      /*!< MD2        (Bit 16)                                    */
 #define CTSUCRA_MD2_Msk        (0x1U)    /*!< MD2        (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_ATUNE2_Pos     (1U)      /*!< ATUNE2     (Bit 17)                                    */
 #define CTSUCRA_ATUNE2_Msk     (0x2U)    /*!< ATUNE2     (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_LOAD_Pos       (2U)      /*!< LOAD       (Bit 18)                                    */
 #define CTSUCRA_LOAD_Msk       (0xcU)    /*!< LOAD       (Bitfield-Mask: 0x03)                       */
 #define CTSUCRA_POSEL_Pos      (4U)      /*!< POSEL      (Bit 20)                                    */
 #define CTSUCRA_POSEL_Msk      (0x30U)   /*!< POSEL      (Bitfield-Mask: 0x03)                       */
 #define CTSUCRA_SDPSEL_Pos     (6U)      /*!< SDPSEL     (Bit 22)                                    */
 #define CTSUCRA_SDPSEL_Msk     (0x40U)   /*!< SDPSEL     (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_PCSEL_Pos      (7U)      /*!< PCSEL      (Bit 23)                                    */
 #define CTSUCRA_PCSEL_Msk      (0x80U)   /*!< PCSEL      (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_STCLK_Pos      (8U)      /*!< STCLK      (Bit 24)                                    */
 #define CTSUCRA_STCLK_Msk      (0x3f00U) /*!< STCLK      (Bitfield-Mask: 0x3f)                       */
 #define CTSUCRA_DCMODE_Pos     (14U)     /*!< DCMODE     (Bit 30)                                    */
 #define CTSUCRA_DCMODE_Msk     (0x4000U) /*!< DCMODE     (Bitfield-Mask: 0x01)                       */
 #define CTSUCRA_DCBACK_Pos     (15U)     /*!< DCBACK     (Bit 31)                                    */
 #define CTSUCRA_DCBACK_Msk     (0x8000U) /*!< DCBACK     (Bitfield-Mask: 0x01)                       */
/* ======================================================  CTSUCRBL     ======================================================= */
 #define CTSUCRB_PRRATIO_Pos    (0U)      /*!< PRRATIO    (Bit 0)                                     */
 #define CTSUCRB_PRRATIO_Msk    (0xfU)    /*!< PRRATIO    (Bitfield-Mask: 0x0f)                       */
 #define CTSUCRB_PRMODE_Pos     (4U)      /*!< PRMODE     (Bit 4)                                     */
 #define CTSUCRB_PRMODE_Msk     (0x30U)   /*!< PRMODE     (Bitfield-Mask: 0x03)                       */
 #define CTSUCRB_SOFF_Pos       (6U)      /*!< SOFF       (Bit 6)                                     */
 #define CTSUCRB_SOFF_Msk       (0x40U)   /*!< SOFF       (Bitfield-Mask: 0x01)                       */
 #define CTSUCRB_PROFF_Pos      (7U)      /*!< PROFF      (Bit 7)                                     */
 #define CTSUCRB_PROFF_Msk      (0x80U)   /*!< PROFF      (Bitfield-Mask: 0x01)                       */
 #define CTSUCRB_SST_Pos        (8U)      /*!< SST        (Bit 8)                                     */
 #define CTSUCRB_SST_Msk        (0xff00U) /*!< SST        (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUCRBH     ======================================================= */
 #define CTSUCRB_SSMOD_Pos      (8U)      /*!< SSMOD      (Bit 24)                                    */
 #define CTSUCRB_SSMOD_Msk      (0x700U)  /*!< SSMOD      (Bitfield-Mask: 0x07)                       */
 #define CTSUCRB_SSCNT_Pos      (12U)     /*!< SSCNT      (Bit 28)                                    */
 #define CTSUCRB_SSCNT_Msk      (0x3000U) /*!< SSCNT      (Bitfield-Mask: 0x03)                       */
/* ======================================================  CTSUMCHL     ======================================================= */
 #define CTSUMCH_MCH0_Pos       (0U)      /*!< MCH0       (Bit 0)                                     */
 #define CTSUMCH_MCH0_Msk       (0x3fU)   /*!< MCH0       (Bitfield-Mask: 0x3f)                       */
 #define CTSUMCH_MCH1_Pos       (8U)      /*!< MCH1       (Bit 8)                                     */
 #define CTSUMCH_MCH1_Msk       (0x3f00U) /*!< MCH1       (Bitfield-Mask: 0x3f)                       */
/* ======================================================  CTSUMCHH     ======================================================= */
 #define CTSUMCH_MCA0_Pos       (0U)      /*!< MCA0       (Bit 16)                                    */
 #define CTSUMCH_MCA0_Msk       (0x1U)    /*!< MCA0       (Bitfield-Mask: 0x01)                       */
 #define CTSUMCH_MCA1_Pos       (1U)      /*!< MCA1       (Bit 17)                                    */
 #define CTSUMCH_MCA1_Msk       (0x2U)    /*!< MCA1       (Bitfield-Mask: 0x01)                       */
 #define CTSUMCH_MCA2_Pos       (2U)      /*!< MCA2       (Bit 18)                                    */
 #define CTSUMCH_MCA2_Msk       (0x4U)    /*!< MCA2       (Bitfield-Mask: 0x01)                       */
 #define CTSUMCH_MCA3_Pos       (3U)      /*!< MCA3       (Bit 19)                                    */
 #define CTSUMCH_MCA3_Msk       (0x8U)    /*!< MCA3       (Bitfield-Mask: 0x01)                       */
/* ======================================================  CTSUCHACAL   ======================================================= */
/* ======================================================  CTSUCHACAH   ======================================================= */
/* ======================================================  CTSUCHACBL   ======================================================= */
/* ======================================================  CTSUCHACBH   ======================================================= */
/* ======================================================  CTSUCHTRCAL  ======================================================= */
/* ======================================================  CTSUCHTRCAH  ======================================================= */
/* ======================================================  CTSUCHTRCBL  ======================================================= */
/* ======================================================  CTSUCHTRCBH  ======================================================= */
/* ======================================================  CTSUSRL      ======================================================= */
 #define CTSUSR_MFC_Pos             (0U)       /*!< MFC        (Bit 0)                                     */
 #define CTSUSR_MFC_Msk             (0x3U)     /*!< MFC        (Bitfield-Mask: 0x03)                       */
 #define CTSUSR_ICOMPRST_Pos        (5U)       /*!< ICOMPRST   (Bit 5)                                     */
 #define CTSUSR_ICOMPRST_Msk        (0x20U)    /*!< ICOMPRST   (Bitfield-Mask: 0x01)                       */
 #define CTSUSR_ICOMP1_Pos          (6U)       /*!< ICOMP1     (Bit 6)                                     */
 #define CTSUSR_ICOMP1_Msk          (0x40U)    /*!< ICOMP1     (Bitfield-Mask: 0x01)                       */
 #define CTSUSR_ICOMP0_Pos          (7U)       /*!< ICOMP0     (Bit 7)                                     */
 #define CTSUSR_ICOMP0_Msk          (0x80U)    /*!< ICOMP0     (Bitfield-Mask: 0x01)                       */
 #define CTSUSR_STC_Pos             (8U)       /*!< STC        (Bit 8)                                     */
 #define CTSUSR_STC_Msk             (0x700U)   /*!< STC        (Bitfield-Mask: 0x07)                       */
 #define CTSUSR_DTSR_Pos            (12U)      /*!< DTSR       (Bit 12)                                    */
 #define CTSUSR_DTSR_Msk            (0x1000U)  /*!< DTSR       (Bitfield-Mask: 0x01)                       */
 #define CTSUSR_SENSOVF_Pos         (13U)      /*!< SENSOVF    (Bit 13)                                    */
 #define CTSUSR_SENSOVF_Msk         (0x2000U)  /*!< SENSOVF    (Bitfield-Mask: 0x01)                       */
 #define CTSUSR_PS_Pos              (15U)      /*!< PS         (Bit 15)                                    */
 #define CTSUSR_PS_Msk              (0x8000U)  /*!< PS         (Bitfield-Mask: 0x01)                       */
/* ======================================================  CTSUSO0      ======================================================= */
 #define CTSUSO_SO_Pos              (0U)       /*!< SO         (Bit 0)                                     */
 #define CTSUSO_SO_Msk              (0x3ffU)   /*!< SO         (Bitfield-Mask: 0x3ff)                      */
 #define CTSUSO_SNUM_Pos            (10U)      /*!< SNUM       (Bit 10)                                    */
 #define CTSUSO_SNUM_Msk            (0x3fc00U) /*!< SNUM       (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUSO1      ======================================================= */
 #define CTSUSO_SSDIV_Pos           (4U)       /*!< SSDIV      (Bit 20)                                    */
 #define CTSUSO_SSDIV_Msk           (0xf0U)    /*!< SSDIV      (Bitfield-Mask: 0x0f)                       */
 #define CTSUSO_SDPA_Pos            (8U)       /*!< SDPA       (Bit 24)                                    */
 #define CTSUSO_SDPA_Msk            (0xff00U)  /*!< SDPA       (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUSC       ======================================================= */
 #define CTSUSCNT_SENSCNT_Pos       (0U)       /*!< SENSCNT    (Bit 0)                                     */
 #define CTSUSCNT_SENSCNT_Msk       (0xffffU)  /*!< SENSCNT    (Bitfield-Mask: 0xffff)                     */
/* ======================================================  CTSUUC       ======================================================= */
/* ======================================================  CTSUDBGR0    ======================================================= */
 #define CTSUCALIB_TSOD_Pos         (2U)       /*!< TSOD       (Bit 2)                                     */
 #define CTSUCALIB_TSOD_Msk         (0x4U)     /*!< TSOD       (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_DRV_Pos          (3U)       /*!< DRV        (Bit 3)                                     */
 #define CTSUCALIB_DRV_Msk          (0x8U)     /*!< DRV        (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_CLKSEL_Pos       (4U)       /*!< CLKSEL     (Bit 4)                                     */
 #define CTSUCALIB_CLKSEL_Msk       (0x30U)    /*!< CLKSEL     (Bitfield-Mask: 0x03)                       */
 #define CTSUCALIB_TSOC_Pos         (7U)       /*!< TSOC       (Bit 7)                                     */
 #define CTSUCALIB_TSOC_Msk         (0x80U)    /*!< TSOC       (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_CNTRDSEL_Pos     (8U)       /*!< CNTRDSEL   (Bit 8)                                     */
 #define CTSUCALIB_CNTRDSEL_Msk     (0x100U)   /*!< CNTRDSEL   (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_IOC_Pos          (9U)       /*!< IOC        (Bit 9)                                     */
 #define CTSUCALIB_IOC_Msk          (0x200U)   /*!< IOC        (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_DCOFF_Pos        (11U)      /*!< DCOFF      (Bit 11)                                    */
 #define CTSUCALIB_DCOFF_Msk        (0x800U)   /*!< DCOFF      (Bitfield-Mask: 0x01)                       */
/* ======================================================  CTSUDBGR1    ======================================================= */
 #define CTSUCALIB_DACMSEL_Pos      (8U)       /*!< DACMSEL    (Bit 24)                                    */
 #define CTSUCALIB_DACMSEL_Msk      (0x100U)   /*!< DACMSEL    (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_DACCARRY_Pos     (9U)       /*!< DACCARRY   (Bit 25)                                    */
 #define CTSUCALIB_DACCARRY_Msk     (0x200U)   /*!< DACCARRY   (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_SUMSEL_Pos       (26U)      /*!< SUMSEL     (Bit 26)                                    */
 #define CTSUCALIB_SUMSEL_Msk       (0x400U)   /*!< SUMSEL     (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_SUCARRY_Pos      (11U)      /*!< SUCARRY    (Bit 27)                                    */
 #define CTSUCALIB_SUCARRY_Msk      (0x800U)   /*!< SUCARRY    (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_DACCLK_Pos       (12U)      /*!< DACCLK     (Bit 28)                                    */
 #define CTSUCALIB_DACCLK_Msk       (0x1000U)  /*!< DACCLK     (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_CCOCLK_Pos       (13U)      /*!< CCOCLK     (Bit 29)                                    */
 #define CTSUCALIB_CCOCLK_Msk       (0x2000U)  /*!< CCOCLK     (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_CCOCALIB_Pos     (14U)      /*!< CCOCALIB   (Bit 30)                                    */
 #define CTSUCALIB_CCOCALIB_Msk     (0x4000U)  /*!< CCOCALIB   (Bitfield-Mask: 0x01)                       */
 #define CTSUCALIB_TXREV_Pos        (15U)      /*!< TXREV      (Bit 31)                                    */
 #define CTSUCALIB_TXREV_Msk        (0x8000U)  /*!< TXREV      (Bitfield-Mask: 0x01)                       */
/* ======================================================  CTSUSUCLK0   ======================================================= */
 #define CTSUSUCLKA_SUADJ0_Pos      (0U)       /*!< SUADJ0     (Bit 0)                                     */
 #define CTSUSUCLKA_SUADJ0_Msk      (0xffU)    /*!< SUADJ0     (Bitfield-Mask: 0xff)                       */
 #define CTSUSUCLKA_SUMULTI0_Pos    (8U)       /*!< SUMULTI0   (Bit 8)                                     */
 #define CTSUSUCLKA_SUMULTI0_Msk    (0xff00U)  /*!< SUMULTI0   (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUSUCLK1   ======================================================= */
 #define CTSUSUCLKA_SUADJ1_Pos      (0U)       /*!< SUADJ1     (Bit 16)                                    */
 #define CTSUSUCLKA_SUADJ1_Msk      (0xffU)    /*!< SUADJ1     (Bitfield-Mask: 0xff)                       */
 #define CTSUSUCLKA_SUMULTI1_Pos    (8U)       /*!< SUMULTI1   (Bit 24)                                    */
 #define CTSUSUCLKA_SUMULTI1_Msk    (0xff00U)  /*!< SUMULTI1   (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUSUCLK2   ======================================================= */
 #define CTSUSUCLKB_SUADJ2_Pos      (0U)       /*!< SUADJ2     (Bit 0)                                     */
 #define CTSUSUCLKB_SUADJ2_Msk      (0xffU)    /*!< SUADJ2     (Bitfield-Mask: 0xff)                       */
 #define CTSUSUCLKB_SUMULTI2_Pos    (8U)       /*!< SUMULTI2   (Bit 8)                                     */
 #define CTSUSUCLKB_SUMULTI2_Msk    (0xff00U)  /*!< SUMULTI2   (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUSUCLK3   ======================================================= */
 #define CTSUSUCLKB_SUADJ3_Pos      (0U)       /*!< SUADJ3     (Bit 16)                                    */
 #define CTSUSUCLKB_SUADJ3_Msk      (0xffU)    /*!< SUADJ3     (Bitfield-Mask: 0xff)                       */
 #define CTSUSUCLKB_SUMULTI3_Pos    (8U)       /*!< SUMULTI3   (Bit 24)                                    */
 #define CTSUSUCLKB_SUMULTI3_Msk    (0xff00U)  /*!< SUMULTI3   (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUOPTL     ======================================================= */
 #define CTSUOPTL_CCOCFEN_Pos       (0U)       /*!< CCOCFEN    (Bit 0)                                     */
 #define CTSUOPTL_CCOCFEN_Msk       (0x0001U)  /*!< CCOCFEN    (Bitfield-Mask: 0x01)                       */
 #define CTSUOPTL_MCACFEN_Pos       (1U)       /*!< MCACFEN    (Bit 1)                                     */
 #define CTSUOPTL_MCACFEN_Msk       (0x0002U)  /*!< MCACFEN    (Bitfield-Mask: 0x01)                       */
 #define CTSUOPTL_MAJIRIMD_Pos      (2U)       /*!< MAJIRIMD   (Bit 2)                                     */
 #define CTSUOPTL_MAJIRIMD_Msk      (0x0004U)  /*!< MAJIRIMD   (Bitfield-Mask: 0x01)                       */
 #define CTSUOPTL_DTCLESS_Pos       (4U)       /*!< DTCLESS    (Bit 4)                                     */
 #define CTSUOPTL_DTCLESS_Msk       (0x0010U)  /*!< DTCLESS    (Bitfield-Mask: 0x01)                       */
 #define CTSUOPTL_MTUCFEN_Pos       (5U)       /*!< MTUCFEN    (Bit 5)                                     */
 #define CTSUOPTL_MTUCFEN_Msk       (0x0020U)  /*!< MTUCFEN    (Bitfield-Mask: 0x01)                       */
 #define CTSUOPTL_AJFEN_Pos         (8U)       /*!< AJFEN      (Bit 8)                                     */
 #define CTSUOPTL_AJFEN_Msk         (0x0100U)  /*!< AJFEN      (Bitfield-Mask: 0x01)                       */
 #define CTSUOPTL_AJINTC_Pos        (9U)       /*!< AJINTC     (Bit 9)                                     */
 #define CTSUOPTL_AJINTC_Msk        (0x0200U)  /*!< AJINTC     (Bitfield-Mask: 0x01)                       */
/* ======================================================  CTSUOPTH     ======================================================= */
 #define CTSUOPTH_SCACTB_Pos        (0U)       /*!< SCACTB     (Bit 0)                                     */
 #define CTSUOPTH_SCACTB_Msk        (0x000fU)  /*!< SCACTB     (Bitfield-Mask: 0x000f)                     */
/* ======================================================  CTSUSCTACTL  ======================================================= */
/* ======================================================  CTSUSCTACTH  ======================================================= */
/* ======================================================  CTSUMACT1L   ======================================================= */
 #define CTSUMACT1L_SO_Pos          (0U)       /*!< SO1        (Bit 0)                                     */
 #define CTSUMACT1L_SO_Msk          (0x03ffU)  /*!< SO1        (Bitfield-Mask: 0x03ff)                     */
/* ======================================================  CTSUMACT1H   ======================================================= */
/* ======================================================  CTSUMACT2L   ======================================================= */
 #define CTSUMACT2L_SO_Pos          (0U)       /*!< SO2        (Bit 0)                                     */
 #define CTSUMACT2L_SO_Msk          (0x03ffU)  /*!< SO2        (Bitfield-Mask: 0x03ff)                     */
/* ======================================================  CTSUMACT2H   ======================================================= */
/* ======================================================  CTSUMACT3L   ======================================================= */
 #define CTSUMACT3L_SO_Pos          (0U)       /*!< SO3        (Bit 0)                                     */
 #define CTSUMACT3L_SO_Msk          (0x03ffU)  /*!< SO3        (Bitfield-Mask: 0x03ff)                     */
/* ======================================================  CTSUMACT3H   ======================================================= */
/* ======================================================  CTSUAJCRL    ======================================================= */
 #define CTSUAJCRL_TLOT_Pos         (0U)       /*!< TLOT       (Bit 0)                                     */
 #define CTSUAJCRL_TLOT_Msk         (0x00ffU)  /*!< TLOT       (Bitfield-Mask: 0xff)                       */
 #define CTSUAJCRL_THOT_Pos         (8U)       /*!< THOT       (Bit 8)                                     */
 #define CTSUAJCRL_THOT_Msk         (0xff00U)  /*!< THOT       (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUAJCRH    ======================================================= */
 #define CTSUAJCRH_BLINI_Pos        (0U)       /*!< BLINI      (Bit 0)                                     */
 #define CTSUAJCRH_BLINI_Msk        (0x0001U)  /*!< BLINI      (Bitfield-Mask: 0x01)                       */
 #define CTSUAJCRH_JC_Pos           (4U)       /*!< JC         (Bit 4)                                     */
 #define CTSUAJCRH_JC_Msk           (0x0030U)  /*!< JC         (Bitfield-Mask: 0x03)                       */
 #define CTSUAJCRH_AJMMAT_Pos       (8U)       /*!< AJMMAT     (Bit 8)                                     */
 #define CTSUAJCRH_AJMMAT_Msk       (0x0f00U)  /*!< AJMMAT     (Bitfield-Mask: 0x0f)                       */
 #define CTSUAJCRH_AJBMAT_Pos       (12U)      /*!< AJBMAT     (Bit 12)                                    */
 #define CTSUAJCRH_AJBMAT_Msk       (0xf000U)  /*!< AJBMAT     (Bitfield-Mask: 0x0f)                       */
/* ======================================================  CTSUAJTHRL   ======================================================= */
/* ======================================================  CTSUAJTHRH   ======================================================= */
/* ======================================================  CTSUAJMMARL  ======================================================= */
 #define CTSUAJMMARL_AJMMATI_Pos    (0U)       /*!< AJMMATI    (Bit 0)                                     */
 #define CTSUAJMMARL_AJMMATI_Msk    (0x000fU)  /*!< AJMMATI    (Bitfield-Mask: 0x000f)                     */
 #define CTSUAJMMARL_AJMMR_Pos      (5U)       /*!< AJMMAR     (Bit 5)                                     */
 #define CTSUAJMMARL_AJMMR_Msk      (0xffe0U)  /*!< AJMMAR     (Bitfield-Mask: 0x0ffe)                     */
/* ======================================================  CTSUAJMMARH  ======================================================= */
/* ======================================================  CTSUAJBLACL  ======================================================= */
/* ======================================================  CTSUAJBLACH  ======================================================= */
/* ======================================================  CTSUAJBLARL  ======================================================= */
/* ======================================================  CTSUAJBLARH  ======================================================= */
/* ======================================================  CTSUAJRRL    ======================================================= */
 #define CTSUAJRRL_TJR0_Pos        (0U)      /*!< TJR0       (Bit 0)                                     */
 #define CTSUAJRRL_TJR0_Msk        (0x0001U) /*!< TJR0       (Bitfield-Mask: 0x01)                       */
 #define CTSUAJRRL_TJR1_Pos        (1U)      /*!< TJR1       (Bit 1)                                     */
 #define CTSUAJRRL_TJR1_Msk        (0x0002U) /*!< TJR1       (Bitfield-Mask: 0x01)                       */
 #define CTSUAJRRL_TJR2_Pos        (2U)      /*!< TJR2       (Bit 2)                                     */
 #define CTSUAJRRL_TJR2_Msk        (0x0004U) /*!< TJR2       (Bitfield-Mask: 0x01)                       */
 #define CTSUAJRRL_TJR3_Pos        (3U)      /*!< TJR3       (Bit 3)                                     */
 #define CTSUAJRRL_TJR3_Msk        (0x0008U) /*!< TJR3       (Bitfield-Mask: 0x01)                       */
 #define CTSUAJRRL_FJR_Pos         (4U)      /*!< FJR        (Bit 4)                                     */
 #define CTSUAJRRL_FJR_Msk         (0x0010U) /*!< FJR        (Bitfield-Mask: 0x01)                       */
 #define CTSUAJRRL_SJCCR_Pos       (8U)      /*!< SJCCR      (Bit 8)                                     */
 #define CTSUAJRRL_SJCCR_Msk       (0xff00U) /*!< SJCCR      (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUTRG      ======================================================= */
 #define CTSUTRG_CTSUTRGSEL_Pos    (0U)      /*!< CTSUTRGSEL (Bit 0)                                     */
 #define CTSUTRG_CTSUTRGSEL_Msk    (0x03U)   /*!< CTSUTRGSEL (Bitfield-Mask: 0x03)                       */
 #define CTSUTRG_CTSUTRGEN_Pos     (7U)      /*!< CTSUTRGEN  (Bit 7)                                     */
 #define CTSUTRG_CTSUTRGEN_Msk     (0x80U)   /*!< CTSUTRGEN  (Bitfield-Mask: 0x01)                       */
/* ======================================================  CTSUTRIM0    ======================================================= */
 #define CTSUTRIM0_RTRIM_Pos       (0U)      /*!< RTRIM      (Bit 0)                                     */
 #define CTSUTRIM0_RTRIM_Msk       (0xffU)   /*!< RTRIM      (Bitfield-Mask: 0xff)                       */
 #define CTSUTRIM0_DACTRIM_Pos     (8U)      /*!< DACTRIM    (Bit 8)                                     */
 #define CTSUTRIM0_DACTRIM_Msk     (0xff00U) /*!< DACTRIM    (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUTRIM1    ======================================================= */
 #define CTSUTRIM1_SUADJD_Pos      (0U)      /*!< SUADJD     (Bit 0)                                     */
 #define CTSUTRIM1_SUADJD_Msk      (0xffU)   /*!< SUADJD     (Bitfield-Mask: 0xff)                       */
 #define CTSUTRIM1_TRESULT4_Pos    (8U)      /*!< TRESULT4   (Bit 8)                                     */
 #define CTSUTRIM1_TRESULT4_Msk    (0xff00U) /*!< TRESULT4   (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUTRIM2    ======================================================= */
 #define CTSUTRIM2_TRESULT0_Pos    (0U)      /*!< TRESULT0   (Bit 0)                                     */
 #define CTSUTRIM2_TRESULT0_Msk    (0xffU)   /*!< TRESULT0   (Bitfield-Mask: 0xff)                       */
 #define CTSUTRIM2_TRESULT1_Pos    (8U)      /*!< TRESULT1   (Bit 8)                                     */
 #define CTSUTRIM2_TRESULT1_Msk    (0xff00U) /*!< TRESULT1   (Bitfield-Mask: 0xff)                       */
/* ======================================================  CTSUTRIM3    ======================================================= */
 #define CTSUTRIM3_TRESULT2_Pos    (0U)      /*!< TRESULT2   (Bit 0)                                     */
 #define CTSUTRIM3_TRESULT2_Msk    (0xffU)   /*!< TRESULT2   (Bitfield-Mask: 0xff)                       */
 #define CTSUTRIM3_TRESULT3_Pos    (8U)      /*!< TRESULT3   (Bit 8)                                     */
 #define CTSUTRIM3_TRESULT3_Msk    (0xff00U) /*!< TRESULT3   (Bitfield-Mask: 0xff)                       */
#endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** CTSU run state */
typedef enum e_ctsu_state
{
    CTSU_STATE_INIT,                   ///< Not open.
    CTSU_STATE_IDLE,                   ///< Opened.
    CTSU_STATE_SCANNING,               ///< Scanning now.
    CTSU_STATE_SCANNED                 ///< Scan end.
} ctsu_state_t;

/** CTSU Initial offset tuning status */
typedef enum e_ctsu_tuning
{
    CTSU_TUNING_INCOMPLETE,            ///< Initial offset tuning incomplete
    CTSU_TUNING_COMPLETE               ///< Initial offset tuning complete
} ctsu_tuning_t;

/** CTSU Correction status */
typedef enum e_ctsu_correction_status
{
    CTSU_CORRECTION_INIT,              ///< Correction initial status.
    CTSU_CORRECTION_RUN,               ///< Correction scan running.
    CTSU_CORRECTION_COMPLETE,          ///< Correction complete.
    CTSU_CORRECTION_ERROR              ///< Correction error.
} ctsu_correction_status_t;

#if (BSP_FEATURE_CTSU_VERSION == 1)
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)

/** CTSU Diagnosis status */
typedef enum e_ctsu_diagnosis_status
{
    CTSU_DIAG_INIT,                    ///< Diagnosis initial status.
    CTSU_DIAG_OUTPUT_VOLTAGE,          ///< Diagnosis of output voltage running.
    CTSU_DIAG_ADC_ERROR,               ///< Diagnosis ADC open error.
    CTSU_DIAG_OVER_VOLTAGE,            ///< Diagnosis of over_voltage running.
    CTSU_DIAG_CCO_HIGH,                ///< Diagnosis of oscillator 19.2uA running.
    CTSU_DIAG_CCO_LOW,                 ///< Diagnosis of oscillator 2.4uA running.
    CTSU_DIAG_SSCG,                    ///< Diagnosis of sscg_oscillator running.
    CTSU_DIAG_DAC,                     ///< Diagnosis of dac running.
    CTSU_DIAG_COMPLETE                 ///< Diagnosis complete.
} ctsu_diagnosis_status_t;
 #endif
#endif

#if (BSP_FEATURE_CTSU_VERSION == 2)
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)

/** CTSU Diagnosis status */
typedef enum e_ctsu_diagnosis_state
{
    CTSU_DIAG_INIT,                    ///< Diagnosis initial status.
    CTSU_DIAG_OUTPUT_VOLTAGE,          ///< Diagnosis of output voltage running.
    CTSU_DIAG_OVER_VOLTAGE,            ///< Diagnosis of over voltage running.
    CTSU_DIAG_OVER_CURRENT,            ///< Diagnosis of over current running.
    CTSU_DIAG_LOAD_RESISTANCE,         ///< Diagnosis of load resistance running.
    CTSU_DIAG_CURRENT_SOURCE,          ///< Diagnosis of current source running.
    CTSU_DIAG_SENSCLK,                 ///< Diagnosis of SENCLK running.
    CTSU_DIAG_SUCLK,                   ///< Diagnosis of SUCLK running.
    CTSU_DIAG_CLOCK_RECOVERY,          ///< Diagnosis of clock recovery running.
    CTSU_DIAG_CFC,                     ///< Diagnosis of CFC running.
    CTSU_DIAG_COMPLETE,                ///< Diagnosis complete.
    CTSU_DIAG_ADC_ERROR                ///< Diagnosis ADC open error.
} ctsu_diagnosis_state_t;

 #endif
#endif

/** CTSU range definition */
typedef enum e_ctsu_range
{
    CTSU_RANGE_20UA,                   ///< 20uA mode
    CTSU_RANGE_40UA,                   ///< 40uA mode
    CTSU_RANGE_80UA,                   ///< 80uA mode
    CTSU_RANGE_160UA,                  ///< 160uA mode
    CTSU_RANGE_NUM                     ///< number of range
} ctsu_range_t;

/** CTSUWR write register value */
typedef struct st_ctsu_wr
{
#if (BSP_FEATURE_CTSU_VERSION == 2)
    uint32_t ctsuso;                   ///< Copy from ((sdpa << 24) | (ssdiv << 20) | (snum << 10) | so) by Open API.
#else
    uint16_t ctsussc;                  ///< Copy from (ssdiv << 8) by Open API.
    uint16_t ctsuso0;                  ///< Copy from ((snum << 10) | so) by Open API.
    uint16_t ctsuso1;                  ///< Copy from (sdpa << 8) by Open API. ICOG and RICOA is set recommend value.
#endif
} ctsu_ctsuwr_t;

/** Scan buffer data formats (Self) */
#if (BSP_FEATURE_CTSU_VERSION == 2)
typedef uint16_t ctsu_self_buf_t;
#else
typedef struct st_ctsu_self_buf
{
    uint16_t sen;                      ///< Sensor counter data
    uint16_t ref;                      ///< Reference counter data (Not used)
} ctsu_self_buf_t;
#endif

typedef struct st_ctsu_data
{
    uint16_t decimal_point_data;
    uint16_t int_data;
} ctsu_data_t;

/** Scan buffer data formats (Mutual) */
#if (BSP_FEATURE_CTSU_VERSION == 2)
typedef uint16_t ctsu_mutual_buf_t;
#else
typedef struct st_ctsu_mutual_buf
{
    uint16_t pri_sen;                  ///< Primary sensor data
    uint16_t pri_ref;                  ///< Primary reference data (Not used)
    uint16_t snd_sen;                  ///< Secondary sensor data
    uint16_t snd_ref;                  ///< Secondary reference data (Not used)
} ctsu_mutual_buf_t;
#endif

/** Correction information */
typedef struct st_ctsu_correction_info
{
    ctsu_correction_status_t status;                               ///< Correction status
    ctsu_ctsuwr_t            ctsuwr;                               ///< Correction scan parameter
    volatile ctsu_self_buf_t scanbuf;                              ///< Correction scan buffer
    uint8_t calculation_error;                                     ///< Overflow or underflow in correction calclation
#if (BSP_FEATURE_CTSU_VERSION == 2)
    uint16_t base_value[CTSU_RANGE_NUM];                           ///< Value of internal registance measurement
    uint16_t error_rate[CTSU_RANGE_NUM];                           ///< Error rate of base vs DAC
    uint16_t dac_value[CTSU_RANGE_NUM][CTSU_CORRECTION_POINT_NUM]; ///< Value of internal DAC measurement with VDC path correction
    uint16_t coef[CTSU_RANGE_NUM][CTSU_CORRECTION_POINT_NUM];      ///< Correction coefficients
 #if (CTSU_CFG_SMS_SUPPORT_ENABLE == 1)
    uint16_t dac_value_edge[CTSU_RANGE_NUM][2];                    ///< Both edge DAC values for SMS
 #endif
#else
    uint16_t first_val;                                            ///< 1st correction value
    uint16_t second_val;                                           ///< 2nd correction value
    uint32_t first_coefficient;                                    ///< 1st correction coefficient
    uint32_t second_coefficient;                                   ///< 2nd correction coefficient
    uint32_t ctsu_clock;                                           ///< CTSU clock [MHz]
#endif
} ctsu_correction_info_t;

#if (BSP_FEATURE_CTSU_VERSION == 1)
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)

/** Diagnosis information */
typedef struct st_ctsu_diag_info
{
    volatile ctsu_diagnosis_status_t state; ///< Diagnosis state
    fsp_err_t test_result;                  ///< Diagnosis test result
    uint8_t   test_count;                   ///< Diagnosis test counter
    uint8_t   measurement_count;            ///< Diagnosis measurement counter
    uint32_t  measurement_sum;              ///< Diagnosis measurement sum
    uint16_t  average_data_pre;             ///< Diagnosis previous average data
    uint8_t   onetime_exec_flag;            ///< Diagnosis one-time flag
    uint16_t  internal_ref_value;           ///< Diagnosis internal reference value
} ctsu_diag_info_t;
 #endif
#endif

#if (BSP_FEATURE_CTSU_VERSION == 2)
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)

/** Diagnosis information */
typedef struct st_ctsu_diag_info
{
    volatile ctsu_diagnosis_state_t state; ///< Diagnosis state
    fsp_err_t test_result;                 ///< Diagnosis test result
    uint8_t   test_count;                  ///< Diagnosis test counter
    uint8_t   measurement_count;           ///< Diagnosis measurement counter
    uint32_t  measurement_sum;             ///< Diagnosis measurement sum
    uint16_t  load_resistance;             ///< Diagnosis load resistance count value
    uint16_t  average_data_pre;            ///< Diagnosis previous average data
    uint8_t   onetime_exec_flag;           ///< Diagnosis one-time flag
} ctsu_diag_info_t;
 #endif
#endif

/** CTSU private control block. DO NOT MODIFY. Initialization occurs when R_CTSU_Open() is called. */
typedef struct st_ctsu_instance_ctrl
{
    uint32_t              open;                    ///< Whether or not driver is open.
    volatile ctsu_state_t state;                   ///< CTSU run state.
    ctsu_cap_t            cap;                     ///< CTSU Scan Start Trigger Select
    ctsu_md_t             md;                      ///< CTSU Measurement Mode Select(copy to cfg)
    ctsu_tuning_t         tuning;                  ///< CTSU Initial offset tuning status.
    uint16_t              num_elements;            ///< Number of elements to scan
    uint16_t              wr_index;                ///< Word index into ctsuwr register array.
    uint16_t              rd_index;                ///< Word index into scan data buffer.
    uint8_t             * p_element_complete_flag; ///< Pointer to complete flag of each element. g_ctsu_element_complete_flag[] is set by Open API.
#if (BSP_FEATURE_CTSU_VERSION == 2)
    uint8_t * p_frequency_complete_flag;           ///< Pointer to complete flag of each frequency. g_ctsu_frequency_complete_flag[] is set by Open API.
#endif
    int32_t                * p_tuning_diff;        ///< Pointer to difference from base value of each element. g_ctsu_tuning_diff[] is set by Open API.
    uint16_t                 average;              ///< CTSU Moving average counter.
    uint16_t                 num_moving_average;   ///< Copy from config by Open API.
    uint8_t                  ctsucr1;              ///< Copy from (atune1 << 3, md << 6) by Open API. CLK, ATUNE0, CSW, and PON is set by HAL driver.
    ctsu_ctsuwr_t          * p_ctsuwr;             ///< CTSUWR write register value. g_ctsu_ctsuwr[] is set by Open API.
    ctsu_self_buf_t        * p_self_raw;           ///< Pointer to Self raw data. g_ctsu_self_raw[] is set by Open API.
    uint16_t               * p_self_corr;          ///< Pointer to Self correction data. g_ctsu_self_corr[] is set by Open API.
    uint16_t               * p_self_mfc;           ///< Pointer to Self multi frequency correction data. g_ctsu_self_mfc[] is set by Open API.
    ctsu_data_t            * p_self_data;          ///< Pointer to Self moving average data. g_ctsu_self_data[] is set by Open API.
    ctsu_mutual_buf_t      * p_mutual_raw;         ///< Pointer to Mutual raw data. g_ctsu_mutual_raw[] is set by Open API.
    uint16_t               * p_mutual_pri_corr;    ///< Pointer to Mutual primary correction data. g_ctsu_mutual_pri_corr[] is set by Open API.
    uint16_t               * p_mutual_snd_corr;    ///< Pointer to Mutual secondary correction data. g_ctsu_mutual_snd_corr[] is set by Open API.
    uint16_t               * p_mutual_pri_mfc;     ///< Pointer to Mutual primary multi frequency correction data. g_ctsu_pri_mutual_mfc[] is set by Open API.
    uint16_t               * p_mutual_snd_mfc;     ///< Pointer to Mutual secondary multi frequency correction data. g_ctsu_snd_mutual_mfc[] is set by Open API.
    ctsu_data_t            * p_mutual_pri_data;    ///< Pointer to Mutual primary moving average data. g_ctsu_mutual_pri_data[] is set by Open API.
    ctsu_data_t            * p_mutual_snd_data;    ///< Pointer to Mutual secondary moving average data. g_ctsu_mutual_snd_data[] is set by Open API.
    ctsu_correction_info_t * p_correction_info;    ///< Pointer to correction info
    ctsu_txvsel_t            txvsel;               ///< CTSU Transmission Power Supply Select
    ctsu_txvsel2_t           txvsel2;              ///< CTSU Transmission Power Supply Select 2 (CTSU2)
    uint8_t                  ctsuchac0;            ///< TS00-TS07 enable mask
    uint8_t                  ctsuchac1;            ///< TS08-TS15 enable mask
    uint8_t                  ctsuchac2;            ///< TS16-TS23 enable mask
    uint8_t                  ctsuchac3;            ///< TS24-TS31 enable mask
    uint8_t                  ctsuchac4;            ///< TS32-TS39 enable mask
    uint8_t                  ctsuchtrc0;           ///< TS00-TS07 mutual-tx mask
    uint8_t                  ctsuchtrc1;           ///< TS08-TS15 mutual-tx mask
    uint8_t                  ctsuchtrc2;           ///< TS16-TS23 mutual-tx mask
    uint8_t                  ctsuchtrc3;           ///< TS24-TS31 mutual-tx mask
    uint8_t                  ctsuchtrc4;           ///< TS32-TS39 mutual-tx mask
    uint16_t                 ctsu_elem_index;      ///< CTSU element index number for serial tuning feature.
#if (BSP_FEATURE_CTSU_VERSION == 2)
    uint8_t * p_selected_freq_self;                ///< Frequency selected by self-capacity
    uint8_t * p_selected_freq_mutual;              ///< Frequency selected by mutual-capacity
#endif
#if (BSP_FEATURE_CTSU_VERSION == 1)
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)
    ctsu_diag_info_t * p_diag_info;                ///< pointer to diagnosis info
 #endif
#endif

#if (BSP_FEATURE_CTSU_VERSION == 2)
    ctsu_range_t range;                            ///< According to atune12. (20uA : 0, 40uA : 1, 80uA : 2, 160uA : 3)
    uint8_t      ctsucr2;                          ///< Copy from (posel, atune1, md) by Open API. FCMODE and SDPSEL and LOAD is set by HAL driver.
 #if (CTSU_CFG_DIAG_SUPPORT_ENABLE == 1)
    ctsu_diag_info_t * p_diag_info;                ///< pointer to diagnosis info
 #endif
 #if (CTSU_CFG_AUTO_JUDGE_ENABLE == 1)
    uint32_t * p_ajthr;                            ///< Array of automatic judgement register write variables. g_ctsu_ajthr[] is set by Open API.
    uint32_t * p_ajmmar;                           ///< Array of automatic judgement register write variables. g_ctsu_ajmmar[] is set by Open API.
    uint32_t * p_ajblact;                          ///< Array of automatic judgement register write variables. g_ctsu_ajblact[] is set by Open API.
    uint32_t * p_ajblar;                           ///< Array of automatic judgement register write variables. g_ctsu_ajblar[] is set by Open API.
    uint32_t * p_ajrr;                             ///< Array of automatic judgement register write variables. g_ctsu_ajrr[] is set by Open API.
    uint8_t    blini_flag;                         ///< Flags for controlling baseline initialization bit for automatic judgement
    uint8_t    ajmmat;                             ///< Copy from config by Open API for automatic judgement
    uint8_t    ajbmat;                             ///< Copy from config by Open  for automatic judgement
 #endif
 #if (CTSU_CFG_AUTO_MULTI_CLOCK_CORRECTION_ENABLE == 1)
    uint32_t * p_mcact1;                           ///< Array of CTSUMCACT1 register write variables. g_ctsu_mcact1[] is set by Open API.
    uint32_t * p_mcact2;                           ///< Array of CTSUMCACT2 register write variables. g_ctsu_mcact2[] is set by Open API.
    uint8_t    mcact_flag;                         ///< Flags for controlling automatic frequency correction setting
 #endif
#endif
    uint8_t            sms;                        ///< Whether or not SMS use.
    ctsu_cfg_t const * p_ctsu_cfg;                 ///< Pointer to initial configurations.
    void (* p_callback)(ctsu_callback_args_t *);   ///< Callback provided when a CTSUFN occurs.
    uint8_t                interrupt_reverse_flag; ///< Flag in which read interrupt and end interrupt are reversed.
    ctsu_event_t           error_status;           ///< error status variable to send to QE for serial tuning.
    ctsu_callback_args_t * p_callback_memory;      ///< Pointer to non-secure memory that can be used to pass arguments to a callback in non-secure memory.
    void const           * p_context;              ///< Placeholder for user data.
    bool     serial_tuning_enable;                 ///< Flag of serial tuning status.
    uint16_t serial_tuning_mutual_cnt;             ///< Word index into ctsuwr register array.
    uint16_t tuning_self_target_value;             ///< Target self value for initial offset tuning.
    uint16_t tuning_mutual_target_value;           ///< Target mutual value for initial offset tuning.
    uint8_t  tsod;                                 ///< Copy from tsod by Open API.
    uint8_t  mec_ts;                               ///< Copy from mec_ts by Open API.
    uint8_t  mec_shield_ts;                        ///< Copy from mec_shield_ts by Open API.
} ctsu_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const ctsu_api_t g_ctsu_on_ctsu;

/** @endcond */

/**********************************************************************************************************************
 * Public Function Prototypes
 **********************************************************************************************************************/
fsp_err_t R_CTSU_Open(ctsu_ctrl_t * const p_ctrl, ctsu_cfg_t const * const p_cfg);
fsp_err_t R_CTSU_ScanStart(ctsu_ctrl_t * const p_ctrl);
fsp_err_t R_CTSU_DataGet(ctsu_ctrl_t * const p_ctrl, uint16_t * p_data);
fsp_err_t R_CTSU_AutoJudgementDataGet(ctsu_ctrl_t * const p_ctrl, uint64_t * p_button_status);
fsp_err_t R_CTSU_ScanStop(ctsu_ctrl_t * const p_ctrl);
fsp_err_t R_CTSU_CallbackSet(ctsu_ctrl_t * const          p_api_ctrl,
                             void (                     * p_callback)(ctsu_callback_args_t *),
                             void const * const           p_context,
                             ctsu_callback_args_t * const p_callback_memory);
fsp_err_t R_CTSU_SmsSet(ctsu_ctrl_t * const p_ctrl,
                        uint16_t          * p_threshold,
                        uint16_t          * p_hysteresis,
                        uint16_t            count_filter);
fsp_err_t R_CTSU_Diagnosis(ctsu_ctrl_t * const p_ctrl);
fsp_err_t R_CTSU_Close(ctsu_ctrl_t * const p_ctrl);
fsp_err_t R_CTSU_SpecificDataGet(ctsu_ctrl_t * const       p_ctrl,
                                 uint16_t                * p_specific_data,
                                 ctsu_specific_data_type_t specific_data_type);
fsp_err_t R_CTSU_DataInsert(ctsu_ctrl_t * const p_ctrl, uint16_t * p_insert_data);
fsp_err_t R_CTSU_OffsetTuning(ctsu_ctrl_t * const p_ctrl);

#endif                                 // R_CTSU_H

/*******************************************************************************************************************//**
 * @} (end addtogroup CTSU)
 **********************************************************************************************************************/
