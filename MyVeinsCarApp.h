//
// Copyright (C) 2016 David Eckhoff <david.eckhoff@fau.de>
//
// Documentation for these modules is at http://veins.car2x.org/
//
// SPDX-License-Identifier: GPL-2.0-or-later
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program; if not, write to the Free Software
// Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
//

#pragma once
//#include <omnetpp.h>
#include "veins/veins.h"

#include "MyBaseApp.h"

using namespace omnetpp;

namespace veins {

/**
 * @brief
 * This is a stub for a typical Veins application layer.
 * Most common functions are overloaded.
 * See MyVeinsCarApp.cc for hints
 *
 * @author David Eckhoff
 *
 */

class VEINS_API MyVeinsCarApp : public MyBaseApp {
public:
    void initialize(int stage) override;
    void finish() override;
    ~MyVeinsCarApp() override;
    const static simsignal_t generatedPktSignal;
    const static simsignal_t generatedPktSignal_app2; // Added for App2

protected:
    void onBSM(DemoSafetyMessage* bsm) override;
    void onWSM(BaseFrame1609_4* wsm) override;
    void onWSA(DemoServiceAdvertisment* wsa) override;

//    void prepareAppMessage();
    void prepareAppMessage(int appId, int userPriority); // Added for App2

    void handleSelfMsg(cMessage* msg) override;
    void handlePositionUpdate(cObject* obj) override;
    //bool hasStopped;
    int currentSubscribedServiceId=-1;
    LAddress::L2Type subscribedServiceSenderMAC;
    simtime_t wsmInterval ;
    cMessage* sendWSMEvt;
    int numSentPackets;
    simtime_t enterTime;
    simtime_t leaveTime;

    //added for lab2
    cMessage* sendWSMEvt_App2; // New timer for App2
    simtime_t wsmInterval_app2;
    int up1;
    int up2;

    bool isSubscribedToApp1;
    bool isSubscribedToApp2;

};

} // namespace veins
