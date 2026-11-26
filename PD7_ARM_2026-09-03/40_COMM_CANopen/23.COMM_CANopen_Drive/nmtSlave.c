/*
  This file is part of CanFestival, a library implementing CanOpen
  Stack.

  Copyright (C): Edouard TISSERANT and Francis DUPIN

  See COPYING file for copyrights details.

  This library is free software; you can redistribute it and/or
  modify it under the terms of the GNU Lesser General Public
  License as published by the Free Software Foundation; either
  version 2.1 of the License, or (at your option) any later version.

  This library is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  Lesser General Public License for more details.

  You should have received a copy of the GNU Lesser General Public
  License along with this library; if not, write to the Free Software
  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307
  USA
*/
/*!
** @file   nmtSlave.c
** @author Edouard TISSERANT and Francis DUPIN
** @date   Tue Jun  5 08:50:53 2007
**
** @brief
**
**
*/
#include "nmtSlave.h"
#include "states.h"
#include "canfestival.h"
#include "sysdep.h"
#include "FD_ObjDict.h"
/*！*/
//
// 按客户需求，接收81 82的nmt命令，将初始化pdo

struct RPDO_Parameter
{
  UNS8 client_obj_Transmission_Type;   /* 0 */
  UNS16 client_obj_Inhibit_Time;       /* 0 */
  UNS8 client_obj_Compatibility_Entry; /* 0 */
  UNS16 client_obj_Event_Timer;        /* 0 */
  UNS8 client_obj_SYNC_start_value;    /* 0 */
};

struct TPDO_Parameter
{
  UNS8 client_obj1800_Transmission_Type;   /* 0 */
  UNS16 client_obj1800_Inhibit_Time;       /* 100 */
  UNS8 client_obj1800_Compatibility_Entry; /* 0 */
  UNS16 client_obj1800_Event_Timer;        /* 0 */
  UNS8 client_obj1800_SYNC_start_value;    /* 1 */
};
struct TPDO_Parameter tpdo_temp[4];
struct RPDO_Parameter rpdo_temp[4];

unsigned char pdoRstore(CO_Data *d)
{

  UNS8 i = 0;
  UNS16 offset = d->firstIndex->PDO_TRS;
  UNS16 lastIndex = d->lastIndex->PDO_TRS;

  if (offset)
    while ((offset <= lastIndex) && (i < 4))
    {
      tpdo_temp[i].client_obj1800_Transmission_Type = *(UNS8 *)d->objdict[offset].pSubindex[2].pObject;   // Transmission_Type										//Transmission_Type
      tpdo_temp[i].client_obj1800_Inhibit_Time = *(UNS16 *)d->objdict[offset].pSubindex[3].pObject;       // Inhibit_Time
      tpdo_temp[i].client_obj1800_Compatibility_Entry = *(UNS8 *)d->objdict[offset].pSubindex[4].pObject; // Compatibility_Entry
      tpdo_temp[i].client_obj1800_Event_Timer = *(UNS16 *)d->objdict[offset].pSubindex[5].pObject;        // Event_Timer
      tpdo_temp[i].client_obj1800_SYNC_start_value = *(UNS8 *)d->objdict[offset].pSubindex[6].pObject;    // SYNC_start_value
      i++;
      offset++;
    };

  i = 0;
  offset = d->firstIndex->PDO_RCV;
  lastIndex = d->lastIndex->PDO_RCV;
  if (offset)
    while ((offset <= lastIndex) && (i < 4))
    {
      rpdo_temp[i].client_obj_Transmission_Type = *(UNS8 *)d->objdict[offset].pSubindex[2].pObject;   // Transmission_Type										//Transmission_Type
      rpdo_temp[i].client_obj_Inhibit_Time = *(UNS16 *)d->objdict[offset].pSubindex[3].pObject;       // Inhibit_Time
      rpdo_temp[i].client_obj_Compatibility_Entry = *(UNS8 *)d->objdict[offset].pSubindex[4].pObject; // Compatibility_Entry
      rpdo_temp[i].client_obj_Event_Timer = *(UNS16 *)d->objdict[offset].pSubindex[5].pObject;        // Event_Timer
      rpdo_temp[i].client_obj_SYNC_start_value = *(UNS8 *)d->objdict[offset].pSubindex[6].pObject;    // SYNC_start_value
      i++;
      offset++;
    };

  return 0;
}

// 移植如nmtslave.c处理
unsigned char pdoReset(CO_Data *d)
{
  UNS8 i = 0;
  UNS16 offset = d->firstIndex->PDO_TRS;
  UNS16 lastIndex = d->lastIndex->PDO_TRS;
  if (offset)
    while ((offset <= lastIndex) && (i < 4))
    {
      *(UNS8 *)d->objdict[offset].pSubindex[2].pObject = tpdo_temp[i].client_obj1800_Transmission_Type;   // Transmission_Type										//Transmission_Type
      *(UNS16 *)d->objdict[offset].pSubindex[3].pObject = tpdo_temp[i].client_obj1800_Inhibit_Time;       // Inhibit_Time
      *(UNS8 *)d->objdict[offset].pSubindex[4].pObject = tpdo_temp[i].client_obj1800_Compatibility_Entry; // Compatibility_Entry
      *(UNS16 *)d->objdict[offset].pSubindex[5].pObject = tpdo_temp[i].client_obj1800_Event_Timer;        // Event_Timer
      *(UNS8 *)d->objdict[offset].pSubindex[6].pObject = tpdo_temp[i].client_obj1800_SYNC_start_value;    // SYNC_start_value
      i++;
      offset++;
    };

  i = 0;
  offset = d->firstIndex->PDO_RCV;
  lastIndex = d->lastIndex->PDO_RCV;
  if (offset)
    while ((offset <= lastIndex) && (i < 4))
    {
      *(UNS8 *)d->objdict[offset].pSubindex[2].pObject = rpdo_temp[i].client_obj_Transmission_Type;      // Transmission_Type										//Transmission_Type
      *(UNS16 *)d->objdict[offset].pSubindex[3].pObject = rpdo_temp[i].client_obj_Inhibit_Time ;       // Inhibit_Time
      *(UNS8 *)d->objdict[offset].pSubindex[4].pObject = rpdo_temp[i].client_obj_Compatibility_Entry ; // Compatibility_Entry
      *(UNS16 *)d->objdict[offset].pSubindex[5].pObject = rpdo_temp[i].client_obj_Event_Timer;           // Event_Timer
      *(UNS8 *)d->objdict[offset].pSubindex[6].pObject = rpdo_temp[i].client_obj_SYNC_start_value;    // SYNC_start_value
      i++;
      offset++;
    };

  // 重新配置PDO参数
  return 0;
}
/**/

/*!
** put the slave in the state wanted by the master
**
** @param d
** @param m
**/
void proceedNMTstateChange(CO_Data *d, Message *m)
{
  if (d->nodeState == Pre_operational ||
      d->nodeState == Operational ||
      d->nodeState == Stopped)
  {

    MSG_WAR(0x3400, "NMT received. for node :  ", (*m).data[1]);

    /* Check if this NMT-message is for this node */
    /* byte 1 = 0 : all the nodes are concerned (broadcast) */

    if (((*m).data[1] == 0) || ((*m).data[1] == *d->bDeviceNodeId))
    {

      switch ((*m).data[0])
      { /* command specifier (cs) */
      case NMT_Start_Node:
        if ((d->nodeState == Pre_operational) || (d->nodeState == Stopped))
          setState(d, Operational);
        break;

      case NMT_Stop_Node:
        if (d->nodeState == Pre_operational ||
            d->nodeState == Operational)
          setState(d, Stopped);
        break;

      case NMT_Enter_PreOperational:
        if (d->nodeState == Operational ||
            d->nodeState == Stopped)
          setState(d, Pre_operational);
        break;

      case NMT_Reset_Node:
        if (d->NMT_Slave_Node_Reset_Callback != NULL)
          d->NMT_Slave_Node_Reset_Callback(d);
        setState(d, Initialisation);

        // 新增
        pdoReset(d);
        break;

      case NMT_Reset_Comunication:
      {
        UNS8 currentNodeId = getNodeId(d);

        if (d->NMT_Slave_Communications_Reset_Callback != NULL)
          d->NMT_Slave_Communications_Reset_Callback(d);
#ifdef CO_ENABLE_LSS
        // LSS changes NodeId here in case lss_transfer.nodeID doesn't
        // match current getNodeId()
        if (currentNodeId != d->lss_transfer.nodeID)
          currentNodeId = d->lss_transfer.nodeID;
#endif

        // clear old NodeId to make SetNodeId reinitializing
        // SDO, EMCY and other COB Ids
        *d->bDeviceNodeId = 0xFF;

        setNodeId(d, currentNodeId);
      }
        setState(d, Initialisation);

        // 新增
        pdoReset(d);
        break;

      } /* end switch */

    } /* end if( ( (*m).data[1] == 0 ) || ( (*m).data[1] ==
         bDeviceNodeId ) ) */
  }
}

/*!
**
**
** @param d
**
** @return
**/
UNS8 slaveSendBootUp(CO_Data *d)
{
  Message m;

#ifdef CO_ENABLE_LSS
  if (*d->bDeviceNodeId == 0xFF)
    return 0;
#endif

  MSG_WAR(0x3407, "Send a Boot-Up msg ", 0);

  /* message configuration */
  {
    UNS16 tmp = NODE_GUARD << 7 | *d->bDeviceNodeId;
    m.cob_id = UNS16_LE(tmp);
  }
  m.rtr = NOT_A_REQUEST;
  m.len = 1;
  m.data[0] = 0x00;

  return canSend(d->canHandle, &m);
}
