/*****************************************************************************
 *
 * MODULE:             JN-AN-1220 ZLO Sensor Demo
 *
 * COMPONENT:          app_reporting.c
 *
 * DESCRIPTION:        ZLO Demo : OccupancySensor Report (Implementation)
 *
 ****************************************************************************
 *
 * This software is owned by NXP B.V. and/or its supplier and is protected
 * under applicable copyright laws. All rights are reserved. We grant You,
 * and any third parties, a license to use this software solely and
 * exclusively on NXP products [NXP Microcontrollers such as JN5168, JN5169,
 * JN5179, JN5189].
 * You, and any third parties must reproduce the copyright and warranty notice
 * and any other legend of ownership on each copy or partial copy of the
 * software.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * Copyright NXP B.V. 2016-2018. All rights reserved
 *
 ***************************************************************************/

/****************************************************************************/
/***        Include files                                                 ***/
/****************************************************************************/
#include <jendefs.h>
#include <string.h>
#include "dbg.h"
#include "ZTimer.h"
#include "app_main.h"
#include "pdum_gen.h"
#include "PDM.h"
#include "app_common.h"
#include "PDM_IDs.h"
#include "zcl_options.h"
#include "app_reporting.h"
#include "App_PulsesSensor.h"
#include "app_zlo_sensor_node.h"
#include "app_nwk_event_handler.h"
#include "app_events.h"
#include "fsl_reset.h"

/****************************************************************************/
/***        Macro Definitions                                             ***/
/****************************************************************************/
#ifndef DEBUG_REPORT
    #define TRACE_REPORT   FALSE
#else
    #define TRACE_REPORT   TRUE
#endif
/****************************************************************************/
/***        Type Definitions                                              ***/
/****************************************************************************/

/*There is just one attributes at this point - Occupancy Attribute */

/****************************************************************************/
/***        Local Function Prototypes                                     ***/
/****************************************************************************/
PRIVATE void vQueueIndexReport(void);

/****************************************************************************/
/***        Exported Variables                                            ***/
/****************************************************************************/
extern const uint8 u8MyEndpoint;
extern uint8_t u8NbFailedTransmit;
/****************************************************************************/
/***        Local Variables                                               ***/
/****************************************************************************/
/*Just one reports for time being*/
PRIVATE tsReports asSavedReports[PULSES_NUMBER_OF_REPORTS];


/****************************************************************************/
/***        Exported Functions                                            ***/
/****************************************************************************/


/****************************************************************************
 *
 * NAME: eRestoreReports
 *
 * DESCRIPTION:
 * Loads the reporting information from the EEPROM/PDM
 *
 * RETURNS:
 * void
 *
 ****************************************************************************/
PUBLIC PDM_teStatus eRestoreReports( void )
{
    /* Restore any report data that is previously saved to flash */
    uint16 u16ByteRead;
    PDM_teStatus eStatusReportReload = PDM_eReadDataFromRecord(PDM_ID_APP_REPORTS,
                                                              asSavedReports,
                                                              sizeof(asSavedReports),
                                                              &u16ByteRead);

    DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: eRestoreReports()=%d", eStatusReportReload);
    /* Restore any application data previously saved to flash */

    return  (eStatusReportReload);
}

/****************************************************************************
 *
 * NAME: vMakeSupportedAttributesReportable
 *
 * DESCRIPTION:
 * Makes the attributes reportable for Occupancy attribute
 *
 * RETURNS:
 * void
 *
 ****************************************************************************/
PUBLIC void vMakeSupportedAttributesReportable(void)
{
    uint16 u16AttributeEnum;
    uint16 u16ClusterId;
    uint8 i;

    tsZCL_AttributeReportingConfigurationRecord*    psAttributeReportingConfigurationRecord;

    DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: vMakeSupportedAttributesReportable()");
    for(i=0; i<PULSES_NUMBER_OF_REPORTS; i++)
    {
        u16AttributeEnum=asSavedReports[i].sAttributeReportingConfigurationRecord.u16AttributeEnum;
        (void)u16AttributeEnum; /* used only by the traces (TRACE=0) */
        u16ClusterId= asSavedReports[i].u16ClusterID;
        psAttributeReportingConfigurationRecord = &(asSavedReports[i].sAttributeReportingConfigurationRecord);
        DBG_vPrintf(TRACE_REPORT, "\r\nCluster %04x Attribute %04x Min %d Max %d IntV %d Direct %d Change %d",
                u16ClusterId,
                u16AttributeEnum,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u16MinimumReportingInterval,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u16MaximumReportingInterval,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u16TimeoutPeriodField,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u8DirectionIsReceived,
                asSavedReports[i].sAttributeReportingConfigurationRecord.uAttributeReportableChange.zint8ReportableChange);
        eZCL_CreateLocalReport( u8MyEndpoint, u16ClusterId, 0, TRUE, psAttributeReportingConfigurationRecord);
    }
}

/****************************************************************************
 *
 * NAME: vLoadDefaultConfigForReportable
 *
 * DESCRIPTION:
 * Loads a default configuration
 *
 * RETURNS:
 * void
 *
 ****************************************************************************/
PUBLIC void vLoadDefaultConfigForReportable(void)
{
    memset(asSavedReports, 0 ,sizeof(asSavedReports));
    int i;
    for (i=0; i<PULSES_NUMBER_OF_REPORTS; i++)
    {
        asSavedReports[i] = asDefaultReports[i];
    }

#if TRACE_REPORT

    DBG_vPrintf(TRACE_REPORT,"\r\nREPORT: vLoadDefaultConfigForReportable()");
    for(i=0; i <PULSES_NUMBER_OF_REPORTS; i++)
    {
        DBG_vPrintf(TRACE_REPORT,"\r\nCluster %04x Type %d Attr %04x Min %d Max %d IntV %d Direct %d Change %d",
                asSavedReports[i].u16ClusterID,
                asSavedReports[i].sAttributeReportingConfigurationRecord.eAttributeDataType,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u16AttributeEnum,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u16MinimumReportingInterval,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u16MaximumReportingInterval,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u16TimeoutPeriodField,
                asSavedReports[i].sAttributeReportingConfigurationRecord.u8DirectionIsReceived,
                asSavedReports[i].sAttributeReportingConfigurationRecord.uAttributeReportableChange.zuint8ReportableChange);
    }
#endif

    /*Save this Records*/
    PDM_eSaveRecordData(PDM_ID_APP_REPORTS,
                        asSavedReports,
                        sizeof(asSavedReports));

}


/****************************************************************************
 *
 * NAME: vSaveReportableRecord
 *
 * DESCRIPTION:
 * Loads a default configuration
 *
 * RETURNS:
 * void
 *
 ****************************************************************************/
PUBLIC void vSaveReportableRecord(  uint16 u16ClusterID,
                                    tsZCL_AttributeReportingConfigurationRecord* psAttributeReportingConfigurationRecord)
{
    int iIndex = 0;

    asSavedReports[iIndex].u16ClusterID=u16ClusterID;
    memcpy( &(asSavedReports[iIndex].sAttributeReportingConfigurationRecord),
            psAttributeReportingConfigurationRecord,
            sizeof(tsZCL_AttributeReportingConfigurationRecord) );

    DBG_vPrintf(TRACE_REPORT,"\r\nREPORT: vSaveReportableRecord()");
    DBG_vPrintf(TRACE_REPORT,"\r\nCluster %04x Type %d Attrib %04x Min %d Max %d IntV %d Direction %d Change %d",
            asSavedReports[iIndex].u16ClusterID,
            asSavedReports[iIndex].sAttributeReportingConfigurationRecord.eAttributeDataType,
            asSavedReports[iIndex].sAttributeReportingConfigurationRecord.u16AttributeEnum,
            asSavedReports[iIndex].sAttributeReportingConfigurationRecord.u16MinimumReportingInterval,
            asSavedReports[iIndex].sAttributeReportingConfigurationRecord.u16MaximumReportingInterval,
            asSavedReports[iIndex].sAttributeReportingConfigurationRecord.u16TimeoutPeriodField,
            asSavedReports[iIndex].sAttributeReportingConfigurationRecord.u8DirectionIsReceived,
            asSavedReports[iIndex].sAttributeReportingConfigurationRecord.uAttributeReportableChange.zuint8ReportableChange );

    /*Save this Records*/
    PDM_eSaveRecordData(PDM_ID_APP_REPORTS,
                        asSavedReports,
                        sizeof(asSavedReports));
}


/* Index confirmed by the coordinator (APS ACK) and index of the pending send.
 * 0xFFFFFFFF at startup: the first wake sends the index. */
PUBLIC uint32 u32ConfirmedIndex = 0xFFFFFFFF;
PRIVATE uint32 u32SentIndex = 0;
PRIVATE bool_t bIndexAckPending = FALSE;
/* Start (ms, awake time) of the wait for the pending index frame's ACK */
PRIVATE uint32 u32IndexAckStartMs = 0;
extern uint32_t OSA_TimeGetMsec(void);

/* Only one index frame in the stack at a time. The stack retries an APS frame
 * by itself (apscMaxFrameRetries) with its original payload; its retry timer is
 * frozen while the device sleeps, so a retry could go out after a newer index
 * sent at the next wake, and zigbee2mqtt then saw the index go back by 1 to 3.
 * The device therefore stays awake (index poll window, no forced sleep) until
 * the stack's ACK/failure event, at most INDEX_ACK_MAX_MS: longer than all the
 * stack's attempts, so past it the frame is over and is given up. */
#define INDEX_ACK_MAX_MS   10000UL

/* Debug: view of the ZCL APDU pool (layout of pdum_gen.c, generated) */
typedef struct
{
    uint8 *au8Storage;
    uint16 u16Size;
    uint16 u16NextAPduInstIdx;
    uint16 u16APduIdx;
} tsDbgAPduInstance;
typedef struct
{
    tsDbgAPduInstance *psAPduInstances;
    uint16 u16FreeListHeadIdx;
    uint16 u16Size;
    uint16 u16NumInstances;
} tsDbgAPdu;
#define psDbgZclPool ((const tsDbgAPdu *)(const void *)&pdum_apduZCL)

/****************************************************************************
 *
 * NAME: vDbgZclApduPool
 *
 * DESCRIPTION:
 * Debug build only: number of free ZCL APDUs and, with bDump, the first
 * bytes of every instance in use (ZCL header + payload), to see which frames
 * keep the pool full.
 *
 ****************************************************************************/
PUBLIC void vDbgZclApduPool(bool_t bDump)
{
    if (TRACE_REPORT)
    {
        uint16 u16Num = psDbgZclPool->u16NumInstances;
        uint8 au8Free[8] = {0};
        uint16 u16Idx = psDbgZclPool->u16FreeListHeadIdx;
        uint16 u16NbFree = 0;
        uint16 i, j;

        /* Walk the free list (bounded: a corrupted chain must not loop) */
        while ((u16Idx < u16Num) && (u16Idx < 8) && !au8Free[u16Idx] && (u16NbFree < u16Num))
        {
            au8Free[u16Idx] = 1;
            u16NbFree++;
            u16Idx = psDbgZclPool->psAPduInstances[u16Idx].u16NextAPduInstIdx;
        }
        DBG_vPrintf(TRACE_REPORT, "\r\nAPDU: ZCL free %d/%d (head %d)", u16NbFree, u16Num,
                    psDbgZclPool->u16FreeListHeadIdx);
        if (bDump)
        {
            for (i = 0; (i < u16Num) && (i < 8); i++)
            {
                tsDbgAPduInstance *psInst = &psDbgZclPool->psAPduInstances[i];
                DBG_vPrintf(TRACE_REPORT, "\r\nAPDU: [%d] %s size %d:", i, au8Free[i] ? "free" : "USED",
                            psInst->u16Size);
                for (j = 0; (j < psInst->u16Size) && (j < 16); j++)
                {
                    DBG_vPrintf(TRACE_REPORT, " %02x", psInst->au8Storage[j]);
                }
            }
        }
    }
}

/* ZCL APDU pool exhausted for good (frames never released by the stack): the
 * index can no longer be sent until the device restarts. The pool can also be
 * full for a moment without any leak (full report: 4 frames at once, plus a
 * received frame), so the device restarts only when the allocation still fails
 * at least APDU_STUCK_RESET_S seconds of wake periods after the first failure. */
#define APDU_STUCK_RESET_S   60UL
PRIVATE bool_t bApduAllocFailed = FALSE;      /* failure not yet cleared by a success */
PRIVATE uint32 u32SecondsSinceApduFail = 0;   /* wake periods elapsed since that failure */

/****************************************************************************
 *
 * NAME: vApduAllocResult
 *
 * DESCRIPTION:
 * Result of every ZCL APDU allocation made for a report. A success clears the
 * failure; a failure that persists APDU_STUCK_RESET_S after the first one
 * saves the counter and restarts the device (network kept, no new pairing).
 *
 ****************************************************************************/
PRIVATE void vApduAllocResult(bool_t bSuccess)
{
    if (bSuccess)
    {
        bApduAllocFailed = FALSE;
        u32SecondsSinceApduFail = 0;
        return;
    }
    vDbgZclApduPool(TRUE);
    if (!bApduAllocFailed)
    {
        bApduAllocFailed = TRUE;
        u32SecondsSinceApduFail = 0;
        DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: no ZCL APDU, restart if still none in %d s", APDU_STUCK_RESET_S);
        return;
    }
    if (u32SecondsSinceApduFail >= APDU_STUCK_RESET_S)
    {
        DBG_vPrintf(TRUE, "\r\n!!! REPORT: ZCL APDU pool still full after %d s, saving counter and restarting !!!",
                    u32SecondsSinceApduFail);
        /* No pulse lost: the index must never go back after the restart */
        PDM_eSaveRecordData(PDM_ID_APP_COUNTER, &sDeviceCounter, sizeof(tsDeviceCounter));
        __disable_irq();
        RESET_SystemReset();
    }
}

/****************************************************************************
 *
 * NAME: vApduPoolWakeTick
 *
 * DESCRIPTION:
 * Called at each timer wake with the period just slept: time elapsed since
 * the first allocation failure (debug build: pool usage trace).
 *
 ****************************************************************************/
PUBLIC void vApduPoolWakeTick(uint32 u32PeriodS)
{
    if (bApduAllocFailed)
    {
        u32SecondsSinceApduFail += u32PeriodS;
    }
    vDbgZclApduPool(FALSE);
}

/****************************************************************************
 *
 * NAME: vSendImmediateIndexReport
 *
 * DESCRIPTION:
 * Sends the index directly to the coordinator WITH an APS ACK (before: to
 * all bindings, without ACK, so a lost report was never resent). The index
 * counts as sent only when the ACK arrives (vIndexAckReceived); otherwise it
 * is resent at the next wake. Stays awake briefly, polling the parent to
 * receive the ACK (with no forced sleep meanwhile).
 *
 ****************************************************************************/
PUBLIC void vSendImmediateIndexReport(void)
{
	PDUM_thAPduInstance myPDUM_thAPduInstance;
	tsZCL_Address sDestinationAddress;
	teZCL_Status eStatus;

	DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: vSendImmediateIndexReport(%d)", (uint32)sDeviceCounter.counter);

	/* Previous index frame still in the stack (waiting for its ACK or being
	 * retried): sending now would let its retry, with an older index, arrive
	 * after this one. The current index goes out when its ACK event arrives
	 * (vIndexAckReceived) or when it is given up (vIndexAckWakeTick). */
	if (bIndexAckPending)
	{
		DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: index %d deferred, index %d still waiting for ACK",
		            (uint32)sDeviceCounter.counter, u32SentIndex);
		/* Stay awake until the stack has finished with the previous frame */
		if (!APP_bPersistantPolling)
		{
			vStartIndexPollWindow();
		}
		return;
	}

	/* get buffer to write the response in*/
	myPDUM_thAPduInstance = hZCL_AllocateAPduInstance();
	/* no buffers - return*/
	if(myPDUM_thAPduInstance == PDUM_INVALID_HANDLE)
	{
		DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: hZCL_AllocateAPduInstance() == PDUM_INVALID_HANDLE, ERROR!");
        vApduAllocResult(FALSE);
	}
	/* Got buffer ? */
	else
	{
		vApduAllocResult(TRUE);
		/* Coordinator, with APS ACK */
		sDestinationAddress.eAddressMode = E_ZCL_AM_SHORT;
		sDestinationAddress.uAddress.u16DestinationAddress = 0x0000;

		u32SentIndex = sDeviceCounter.counter;

		/* ZCL_DISABLE_APS_ACK (zcl_options.h) turns E_ZCL_AM_SHORT into
		 * E_ZCL_AM_SHORT_NO_ACK for every send: without this, the ACK was never
		 * requested and the index never confirmed. ACK re-enabled for this send
		 * only (other ZCL frames stay without ACK). */
		vZCL_DisableAPSACK(FALSE);
		eStatus = eZCL_ReportAttribute(&sDestinationAddress,
													SE_CLUSTER_ID_SIMPLE_METERING,
													0,
													1,
													1,
												   myPDUM_thAPduInstance);
		vZCL_DisableAPSACK(ZCL_DISABLE_APS_ACK);
		DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: eZCL_ReportAttribute() = 0x%02x", eStatus);
		if (E_ZCL_SUCCESS == eStatus)
		{
			DBG_vPrintf(TRACE_REPORT, ", SUCCESS (waiting for ACK)");
			bIndexAckPending = TRUE;
			u32IndexAckStartMs = OSA_TimeGetMsec();
			/* Stay awake and poll the parent to receive the ACK,
			 * unless a window (pairing, rejoin) is already open; an index
			 * window (previous index just confirmed) is restarted */
			if (!APP_bPersistantPolling || bIsIndexPollWindow())
			{
				vStartIndexPollWindow();
			}
		}
		else
		{
			u8NbFailedTransmit++;
			DBG_vPrintf(TRACE_REPORT, ", FAILED");
			/* free buffer for failed send */
			PDUM_eAPduFreeAPduInstance(myPDUM_thAPduInstance);
		}

	}
}

/****************************************************************************
 *
 * NAME: vIndexAckReceived
 *
 * DESCRIPTION:
 * APS ACK received (or failure) for a metering cluster report.
 *
 ****************************************************************************/
PUBLIC void vIndexAckReceived(uint8 u8Status)
{
    if (!bIndexAckPending)
    {
        return;
    }
    bIndexAckPending = FALSE;

    if (u8Status == ZPS_E_SUCCESS)
    {
        u32ConfirmedIndex = u32SentIndex;
        u8NbFailedTransmit = 0;
        DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: index %d confirmed", u32ConfirmedIndex);
        if (bIndexNotConfirmed() && APP_bNodeIsInRunningState() &&
            !bBDBJoinFailed && !bAppRejoinInProgress)
        {
            /* The index changed while waiting (send deferred): send it now,
             * the coordinator is reachable */
            vQueueIndexReport();
        }
        else
        {
            /* No need to stay awake any more */
            vShortenPersistentPollWindow(1);
        }
    }
    else
    {
        u8NbFailedTransmit++;
        DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: no ACK for index %d (status 0x%02x, failures %d)",
                    u32SentIndex, u8Status, u8NbFailedTransmit);
        /* Current index resent at the next wake (bIndexNotConfirmed) */
        vShortenPersistentPollWindow(1);
    }
}

/****************************************************************************
 *
 * NAME: bIndexAckWaitActive
 *
 * DESCRIPTION:
 * Called when the index poll window ends: TRUE to keep it open because the
 * stack still holds the index frame. Past INDEX_ACK_MAX_MS of awake time, the
 * stack has finished its attempts: the frame is given up (counts as a failure)
 * and the current index is resent at the next wake.
 *
 ****************************************************************************/
PUBLIC bool_t bIndexAckWaitActive(void)
{
    if (!bIndexAckPending)
    {
        return FALSE;
    }
    if ((OSA_TimeGetMsec() - u32IndexAckStartMs) < INDEX_ACK_MAX_MS)
    {
        return TRUE;
    }
    bIndexAckPending = FALSE;
    u8NbFailedTransmit++;
    DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: no ACK event for index %d after %d ms, given up (failures %d)",
                u32SentIndex, INDEX_ACK_MAX_MS, u8NbFailedTransmit);
    return FALSE;
}

/****************************************************************************
 *
 * NAME: vIndexAckWakeTick
 *
 * DESCRIPTION:
 * Called at each wake. A frame still pending here means the device slept
 * before the stack's event (window cut by a rejoin, or forced sleep after the
 * 5 min safety net): the stack's timers were frozen, so give it a full wait
 * again, awake, before anything newer is sent.
 *
 ****************************************************************************/
PUBLIC void vIndexAckWakeTick(void)
{
    if (!bIndexAckPending)
    {
        return;
    }
    u32IndexAckStartMs = OSA_TimeGetMsec();
    DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: index %d still waiting for ACK after sleep", u32SentIndex);
    if (!APP_bPersistantPolling && APP_bNodeIsInRunningState() &&
        !bBDBJoinFailed && !bAppRejoinInProgress)
    {
        vStartIndexPollWindow();
    }
}

/****************************************************************************
 *
 * NAME: vQueueIndexReport
 *
 * DESCRIPTION:
 * Queue a send of the current index (APP_E_EVENT_PERIODIC_REPORT).
 *
 ****************************************************************************/
PRIVATE void vQueueIndexReport(void)
{
    APP_tsEvent sAppEvent;
    sAppEvent.eType = APP_E_EVENT_PERIODIC_REPORT;
    if (ZQ_bQueueSend(&APP_msgAppEvents, &sAppEvent) == FALSE)
    {
        DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: index send not queued");
    }
}

/****************************************************************************
 *
 * NAME: bIndexNotConfirmed
 *
 * DESCRIPTION:
 * TRUE as long as the current index has not been confirmed by the coordinator.
 *
 ****************************************************************************/
PUBLIC bool_t bIndexNotConfirmed(void)
{
    return (sDeviceCounter.counter != u32ConfirmedIndex);
}

/****************************************************************************
 *
 * NAME: vSendSingleAttributeReport
 *
 * DESCRIPTION:
 * Send one attribute report to psDestinationAddress, using its own APDU
 * buffer (the stack takes ownership of the buffer on success).
 *
 ****************************************************************************/
PRIVATE void vSendSingleAttributeReport(tsZCL_Address *psDestinationAddress,
                                        uint16 u16ClusterId, uint16 u16AttributeId)
{
    PDUM_thAPduInstance myPDUM_thAPduInstance;
    teZCL_Status eStatus;

    DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: cluster 0x%04x attr 0x%04x", u16ClusterId, u16AttributeId);

    /* get buffer to write the response in*/
    myPDUM_thAPduInstance = hZCL_AllocateAPduInstance();
    /* no buffers - return*/
    if(myPDUM_thAPduInstance == PDUM_INVALID_HANDLE)
    {
        DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: hZCL_AllocateAPduInstance() == PDUM_INVALID_HANDLE, ERROR!");
        vApduAllocResult(FALSE);
        return;
    }
    vApduAllocResult(TRUE);

    /* Attempt to send */
    eStatus = eZCL_ReportAttribute(psDestinationAddress,
                                   u16ClusterId,
                                   u16AttributeId,
                                   1,
                                   1,
                                   myPDUM_thAPduInstance);
    DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: eZCL_ReportAttribute() = 0x%02x", eStatus);
    if (E_ZCL_SUCCESS == eStatus)
    {
        /* No reset of u8NbFailedTransmit here: without an ACK, SUCCESS only
         * means "queued". Only the index ACK (vIndexAckReceived) proves that
         * the coordinator can be reached. */
        DBG_vPrintf(TRACE_REPORT, ", SUCCESS");
    }
    else
    {
        u8NbFailedTransmit++;
        DBG_vPrintf(TRACE_REPORT, ", FAILED");
        /* free buffer for failed send */
        PDUM_eAPduFreeAPduInstance(myPDUM_thAPduInstance);
    }
}

/****************************************************************************
 *
 * NAME: vSendAllAttributeReports
 *
 * DESCRIPTION:
 * Index (energy), battery voltage, battery percentage and temperature
 *
 ****************************************************************************/
PRIVATE void vSendAllAttributeReports(tsZCL_Address *psDestinationAddress)
{
    /* Mesures avant toute émission : juste après un TX la pile bouton chute
     * et la tension serait sous-estimée */
    APP_vRadioTempUpdate(TRUE);
    APP_vGetVoltageBattery();   /* recalcule aussi le pourcentage */

    /* Index always sent to the coordinator with an APS ACK: the full report
     * confirms it too (it used to go without ACK, to the bindings only) */
    vSendImmediateIndexReport();
    vSendSingleAttributeReport(psDestinationAddress, GENERAL_CLUSTER_ID_POWER_CONFIGURATION,
                               E_CLD_PWRCFG_ATTR_ID_BATTERY_VOLTAGE);
    vSendSingleAttributeReport(psDestinationAddress, GENERAL_CLUSTER_ID_POWER_CONFIGURATION,
                               E_CLD_PWRCFG_ATTR_ID_BATTERY_PERCENTAGE_REMAINING);
    vSendSingleAttributeReport(psDestinationAddress, MEASUREMENT_AND_SENSING_CLUSTER_ID_TEMPERATURE_MEASUREMENT,
                               E_CLD_TEMPMEAS_ATTR_ID_MEASURED_VALUE);
}

/****************************************************************************
 *
 * NAME: vSendImmediateAllReport
 *
 * DESCRIPTION:
 * Method to send a report to all bound nodes.
 *
 ****************************************************************************/
PUBLIC void vSendImmediateAllReport(void)
{
    tsZCL_Address sDestinationAddress;

    DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: vSendImmediateAllReport()");

    /* Set the address mode to send to all bound device and don't wait for an ACK*/
    sDestinationAddress.eAddressMode = E_ZCL_AM_BOUND_NON_BLOCKING_NO_ACK; //MJL: was E_ZCL_AM_BOUND_NO_ACK;
    vSendAllAttributeReports(&sDestinationAddress);
}

/****************************************************************************
 *
 * NAME: vSendAllReportToCoordinator
 *
 * DESCRIPTION:
 * Send all attributes directly to the coordinator (works even before the
 * coordinator has created its bindings), e.g. at the end of the pairing.
 *
 ****************************************************************************/
PUBLIC void vSendAllReportToCoordinator(void)
{
    tsZCL_Address sDestinationAddress;

    DBG_vPrintf(TRACE_REPORT, "\r\nREPORT: vSendAllReportToCoordinator()");

    sDestinationAddress.eAddressMode = E_ZCL_AM_SHORT_NO_ACK;
    sDestinationAddress.uAddress.u16DestinationAddress = 0x0000;
    vSendAllAttributeReports(&sDestinationAddress);
}

/****************************************************************************/
/***        END OF FILE                                                   ***/
/****************************************************************************/
