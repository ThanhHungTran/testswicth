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

#include "forte/switch_fbt.h"

#include "forte/datatypes/forte_bool.h"
#include "forte/forte_st_util.h"

using namespace std::literals;
using namespace forte::literals;

namespace forte {
  namespace {
    constexpr std::string_view TypeHash ="v2:SHA3-512:iT_QllZFhhiskhSESgFHAXOswgYYPCYDgNmPFy-7Pm3iodefQFeNqj9n6tb7MCEncIs8gQojxkeZRjPJkhHfxQ=="sv;

    const auto cEventInputNames = std::array{"REQ"_STRID};
    const auto cEventInputTypeIds = std::array{"EInit"_STRID};
    const auto cEventOutputNames = std::array{"CNF"_STRID};
    const auto cDataOutputNames = std::array{"QO"_STRID};
    const SFBInterfaceSpec cFBInterfaceSpec = {
        .mEINames = cEventInputNames,
        .mEITypeNames = cEventInputTypeIds,
        .mEONames = cEventOutputNames,
        .mEOTypeNames = {},
        .mDINames = {},
        .mDONames = cDataOutputNames,
        .mDIONames = {},
        .mSocketNames = {},
        .mPlugNames = {},
    };
  }

  DEFINE_FIRMWARE_FB(FORTE_switch, "switch"_STRID, TypeHash)

  FORTE_switch::FORTE_switch(const StringId paInstanceNameId, CFBContainer &paContainer) :
      CBasicFB(paContainer, cFBInterfaceSpec, paInstanceNameId, {}),
      var_QO(0_BOOL),
      conn_CNF(*this, 0),
      conn_QO(*this, 0, var_QO) {
  }

  void FORTE_switch::setInitialValues() {
    CBasicFB::setInitialValues();
    var_QO = 0_BOOL;
  }

  void FORTE_switch::executeEvent(TEventID paEIID, CEventChainExecutionThread *const paECET) {
    do {
      switch(mECCState) {
        case scmStateSTART:
          if(scmEventREQID == paEIID) enterStatetuON(paECET);
          else return; //no transition cleared
          break;
        case scmStatetuON:
          if(scmEventREQID == paEIID) enterStatetuOFF(paECET);
          else return; //no transition cleared
          break;
        case scmStatetuOFF:
          if(scmEventREQID == paEIID) enterStatetuON(paECET);
          else return; //no transition cleared
          break;
        default:
          DEVLOG_ERROR("The state is not in the valid range! The state value is: %d. The max value can be: 3.", mECCState.operator TForteUInt16 ());
          mECCState = 0; // 0 is always the initial state
          return;
      }
      paEIID = cgInvalidEventID; // we have to clear the event after the first check in order to ensure correct behavior
    } while(true);
  }

  void FORTE_switch::enterStateSTART(CEventChainExecutionThread *const) {
    mECCState = scmStateSTART;
  }

  void FORTE_switch::enterStatetuON(CEventChainExecutionThread *const paECET) {
    mECCState = scmStatetuON;
    alg_turnOn();
    sendOutputEvent(scmEventCNFID, paECET);
  }

  void FORTE_switch::enterStatetuOFF(CEventChainExecutionThread *const paECET) {
    mECCState = scmStatetuOFF;
    alg_turnOff();
    sendOutputEvent(scmEventCNFID, paECET);
  }

  void FORTE_switch::readInputData(TEventID) {
    // nothing to do
  }

  void FORTE_switch::writeOutputData(const TEventID paEIID) {
    switch(paEIID) {
      case scmEventCNFID: {
        writeData(0, var_QO, conn_QO);
        break;
      }
      default:
        break;
    }
  }

  CIEC_ANY *FORTE_switch::getDI(size_t) {
    return nullptr;
  }

  CIEC_ANY *FORTE_switch::getDO(const size_t paIndex) {
    switch(paIndex) {
      case 0: return &var_QO;
    }
    return nullptr;
  }

  CEventConnection *FORTE_switch::getEOConUnchecked(const TPortId paIndex) {
    switch(paIndex) {
      case 0: return &conn_CNF;
    }
    return nullptr;
  }

  CDataConnection **FORTE_switch::getDIConUnchecked(TPortId) {
    return nullptr;
  }

  CDataConnection *FORTE_switch::getDOConUnchecked(const TPortId paIndex) {
    switch(paIndex) {
      case 0: return &conn_QO;
    }
    return nullptr;
  }

  CIEC_ANY *FORTE_switch::getVarInternal(size_t) {
    return nullptr;
  }

  void FORTE_switch::alg_turnOn(void) {

    #line 3 "switch.fbt"
    var_QO = true_BOOL;
  }

  void FORTE_switch::alg_turnOff(void) {

    #line 7 "switch.fbt"
    var_QO = false_BOOL;
  }

}