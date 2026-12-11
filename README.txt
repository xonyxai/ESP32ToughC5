public string[] ProductionConfirmation(Confirmation timeTicket)
{
    string[] confirmationInfo = new string[3];

    try
    {
        // Get Activity proposals and update time ticket fields
        var activityList =  ProductionOrderProposal(timeTicket);


        IRfcFunction rfcCreateConf = _ecc.Repository.CreateFunction("BAPI_PRODORDCONF_CREATE_TT");
        

        IRfcFunction funcCommit = _ecc.Repository.CreateFunction("BAPI_TRANSACTION_COMMIT");
        funcCommit.SetValue("WAIT", "X");

        // Fill Export Structures for the FunctionModule
        IRfcTable ltTimeticket = rfcCreateConf.GetTable("TIMETICKETS");
        ltTimeticket.Insert();
        ltTimeticket.SetValue("ORDERID", timeTicket.WorkOrder.PadLeft(12, '0'));
        ltTimeticket.SetValue("OPERATION", timeTicket.Operation.PadLeft(4, '0'));
        //ltTimeticket.SetValue("PERS_NO", timeTicket.PersonnelNo);
        ltTimeticket.SetValue("NO_OF_EMPLOYEE", timeTicket.EmployeeCnt);
        //ltTimeticket.SetValue("TIMEID_NO", timeTicket.TimeId_No);
        ltTimeticket.SetValue("POSTG_DATE", Convert.ToDateTime(timeTicket.PostingDate));
        ltTimeticket.SetValue("PLANT", timeTicket.PlantCode);
        ltTimeticket.SetValue("CONF_QUAN_UNIT", timeTicket.ConfirmationUnits);
        ltTimeticket.SetValue("YIELD", timeTicket.Yield);
        ltTimeticket.SetValue("REWORK", timeTicket.Rework);
        ltTimeticket.SetValue("CONF_TEXT", timeTicket.ConfirmationTxt);


        // Don't send the Total Scrap Qty or Scrap reason on the first TT confirmation
        ltTimeticket.SetValue("SCRAP", timeTicket.Scrap);
        ltTimeticket.SetValue("DEV_REASON", timeTicket.ScrapReasonCode);


        // Final Confirmation 
        if (timeTicket.Final_Conf)
        {
            ltTimeticket.SetValue("CLEAR_RES", "X");  // Clear open reservations
            ltTimeticket.SetValue("FIN_CONF", "X");   // Set Final Confirmation 
        }

        ltTimeticket.SetValue("CONF_ACTIVITY1", activityList[0].Activity); // Machine Setup Time
        ltTimeticket.SetValue("CONF_ACTI_UNIT1", activityList[0].UOM);

        ltTimeticket.SetValue("CONF_ACTIVITY2", activityList[1].Activity);
        ltTimeticket.SetValue("CONF_ACTI_UNIT2", activityList[1].UOM);

        ltTimeticket.SetValue("CONF_ACTIVITY3", activityList[2].Activity);
        ltTimeticket.SetValue("CONF_ACTI_UNIT3", activityList[2].UOM);

        ltTimeticket.SetValue("CONF_ACTIVITY4", activityList[3].Activity);
        ltTimeticket.SetValue("CONF_ACTI_UNIT4", activityList[3].UOM);

        ltTimeticket.SetValue("CONF_ACTIVITY5", activityList[4].Activity);
        ltTimeticket.SetValue("CONF_ACTI_UNIT5", activityList[4].UOM);

        ltTimeticket.SetValue("CONF_ACTIVITY6", activityList[5].Activity);
        ltTimeticket.SetValue("CONF_ACTI_UNIT6", activityList[5].UOM);

        ltTimeticket.SetValue("EX_CREATED_BY", timeTicket.CreatedBy);
        ltTimeticket.SetValue("EX_CREATED_DATE", timeTicket.PostingDate);

        ltTimeticket.SetValue("EX_CREATED_TIME", timeTicket.PostingDate.GetDateTimeFormats()[113]); // hh:mm:ss

        ltTimeticket.SetValue("EXEC_FIN_DATE", timeTicket.PostingDate);
        ltTimeticket.SetValue("EXEC_FIN_TIME", timeTicket.PostingDate.GetDateTimeFormats()[113]); // hh:mm:ss

        ltTimeticket.SetValue("LOGDATE", Convert.ToDateTime(timeTicket.PostingDate));
        ltTimeticket.SetValue("LOGTIME", timeTicket.PostingDate.GetDateTimeFormats()[113]); // hh:mm:ss


        // Link Confirmation Goods Movement for backflush
        if (timeTicket.Backflush)
        {
            // Fill Export Structures for the FunctionModule
            IRfcTable linkconfgoodsmov = rfcCreateConf.GetTable("LINK_CONF_GOODSMOV");
            linkconfgoodsmov.Insert();
            linkconfgoodsmov.SetValue("INDEX_CONFIRM", 1);
        }



        RfcSessionManager.BeginContext(_ecc);
        rfcCreateConf.Invoke(_ecc);
        funcCommit.Invoke(_ecc);
        RfcSessionManager.EndContext(_ecc);

        try
        {
            IRfcTable retTable = rfcCreateConf.GetTable("DETAIL_RETURN");

  
            // Check return table for confirmation number
            if (retTable.RowCount > 0)
            {
                // Type will be I = Information or E = Error
                if (retTable[0].GetString("TYPE") == "I")
                {
                    confirmationInfo[0] = string.Empty;
                    confirmationInfo[1] = $"{retTable[0].GetString("CONF_NO")}";
                    confirmationInfo[2] = $"{retTable[0].GetString("CONF_CNT")}";
                }
                else
                {
                    throw new Exception($"{retTable[0].GetString("MESSAGE")}");
                }

            }
        }
        catch (RfcInvalidStateException e)
        {
            // The function module returned an ABAP exception, an ABAP message
            // or an ABAP class-based exception...
            throw new Exception($"RfcAbapBaseException: {e.Message}");

        }

    }
    catch (RfcCommunicationException ex)
    {
        confirmationInfo[0] = "ERROR";
        confirmationInfo[1] = $"RfcCommunicationException: {ex.Message}";
        confirmationInfo[2] = string.Empty;
    }
    catch (RfcLogonException ex)
    {
        confirmationInfo[0] = "ERROR";
        confirmationInfo[1] = $"RfcLogonException: {ex.Message}";
        confirmationInfo[2] = string.Empty;
    }
    catch (RfcAbapRuntimeException ex)
    {
        // serious problem on ABAP system side...
        confirmationInfo[0] = "ERROR";
        confirmationInfo[1] = $"RfcAbapRuntimeException: {ex.Message}";
        confirmationInfo[2] = string.Empty;
    }
    catch (RfcAbapBaseException ex)
    {
        // The function module returned an ABAP exception, an ABAP message
        // or an ABAP class-based exception...

        confirmationInfo[0] = "ERROR";
        confirmationInfo[1] = $"RfcAbapBaseException: {ex.Message}";
        confirmationInfo[2] = string.Empty;
    }

    catch (Exception ex)
    {
        confirmationInfo[0] = "ERROR";
        confirmationInfo[1] = $"RfcException: {ex.Message}";
        confirmationInfo[2] = string.Empty;
    }


    return confirmationInfo;
}





























----------------------------------------------------------------------------
M5 TOUGHC5 - SQUARELINE HARDWARE TEST PROGRAM
This code is used to test the Andon Stacklight hardware.


ARDUINO SETUP
Board package: M5Stack 3.3.10 (already installed).
Board: Tools > Board > M5Stack > M5ToughC5.
Libraries: M5Unified 0.3.1, M5GFX 0.3.1, lvgl 8.3.11.
Tools settings:
  Flash Size: 16MB (128Mb)
  Partition Scheme: 16M Flash (3MB APP/9.9MB FATFS)
  PSRAM: Enabled
  USB CDC On Boot: Enabled
  CPU Frequency: 240MHz
Select your device's USB port, click Verify, then Upload.
Serial Monitor: 115200 baud.

LVGL CONFIGURATION
The existing Documents/Arduino/libraries/lv_conf.h already has:
  LV_COLOR_DEPTH 16
  LV_COLOR_16_SWAP 0
  LV_TICK_CUSTOM 1, with millis() as the time source
The sketch supports either the custom tick or manual ticks, without counting
time twice. Do not upgrade LVGL to version 9 for this SquareLine export.

SQUARELINE WORKFLOW
Keep the project at 320 x 240, 16-bit color, LVGL 8.3.11.
Continue exporting UI files into this sketch's ui folder.
Keep the btnHello and lblMessage names (C names ui_btnHello/ui_lblMessage).
The click callback is registered in the .ino after ui_init(); SquareLine
does not need an event action for this example.
The ui_sources.c adapter compiles all six currently exported C files.
If you add screens, fonts, images or a ui_events.c in future, add their
#include lines to ui_sources.c too. Do not also copy the UI to src/.
The HELLO caption is currently a separate ui_Label1 over the button.
The sketch clears its clickable flag. If you remove/rename that label,
remove/update the matching lv_obj_clear_flag line in setup().

HARDWARE
M5Unified/M5GFX initialize the ILI9342C display, CHSC6540 touch controller
(I2C address 0x2E, SDA GPIO2, SCL GPIO3), M5PM1 and M5IOE1 power/reset
controls. No separate touch library or TFT_eSPI setup is needed.
M5GFX 0.3.x uses rotation 0 for native landscape on this board.

LIBRARY UPDATE NOTE
The installed M5Unified 0.2.11 and M5GFX 0.2.17 predate ToughC5 support.
The required update affects other sketches using those shared libraries.
M5GFX 0.3.x changed rotation numbering for some boards; older sketches
using setRotation(1) for native landscape may need setRotation(0).

REFERENCES
https://docs.m5stack.com/en/arduino/toughc5/program
https://docs.m5stack.com/en/arduino/toughc5/touch
https://github.com/m5stack/M5Unified/releases/tag/0.3.1
https://github.com/m5stack/M5GFX/releases/tag/0.3.1
