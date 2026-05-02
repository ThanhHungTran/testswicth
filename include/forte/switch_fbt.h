/*************************************************************************
 *** FORTE Library Element
 ***
 *** This file was generated using the 4DIAC FORTE Export Filter 3.1.0.202603111726!
 ***
 *** Name: switch
 *** Description: Template for a Basic Function Block Type
 *** Version:
 ***     1.0: 2026-05-02/Tran Hung -  -
 *************************************************************************/

#pragma once

#include "forte/basicfb.h"
#include "forte/datatypes/forte_bool.h"
#include "forte/forte_st_util.h"

namespace forte {
  class FORTE_switch final : public CBasicFB {
      DECLARE_FIRMWARE_FB(FORTE_switch)

    private:
      static const TEventID scmEventCNFID = 0;
      static const TEventID scmEventREQID = 0;

      CIEC_ANY *getVarInternal(size_t) override;

      void alg_turnOn(void);
      void alg_turnOff(void);

      static const TForteInt16 scmStateSTART = 0;
      static const TForteInt16 scmStatetuON = 1;
      static const TForteInt16 scmStatetuOFF = 2;

      void enterStateSTART(CEventChainExecutionThread *const paECET);
      void enterStatetuON(CEventChainExecutionThread *const paECET);
      void enterStatetuOFF(CEventChainExecutionThread *const paECET);

      void executeEvent(TEventID paEIID, CEventChainExecutionThread *const paECET) override;

      void readInputData(TEventID paEIID) override;
      void writeOutputData(TEventID paEIID) override;
      void setInitialValues() override;

    public:
      FORTE_switch(StringId paInstanceNameId, CFBContainer &paContainer);

      CIEC_BOOL var_QO;

      CEventConnection conn_CNF;

      COutDataConnection<CIEC_BOOL> conn_QO;

      CIEC_ANY *getDI(size_t) override;
      CIEC_ANY *getDO(size_t) override;
      CEventConnection *getEOConUnchecked(TPortId) override;
      CDataConnection **getDIConUnchecked(TPortId) override;
      CDataConnection *getDOConUnchecked(TPortId) override;

      void evt_REQ(CAnyBitOutputParameter<CIEC_BOOL> paQO) {
        COutputGuard guard_QO(paQO);
        executeEvent(scmEventREQID, nullptr);
        *paQO = var_QO;
      }

      void operator()(CAnyBitOutputParameter<CIEC_BOOL> paQO) {
        evt_REQ(std::forward<CAnyBitOutputParameter<CIEC_BOOL>>(paQO));
      }
  };
}

