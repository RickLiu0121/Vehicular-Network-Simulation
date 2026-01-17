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

#include "MyVeinsRSUApp.h"
#include "MyMac1609_4.h"
#include <cmath>
#include <map>
//#include "MyVeinsCarApp.h"

using namespace veins;

Define_Module(veins::MyVeinsRSUApp);

void MyVeinsRSUApp::initialize(int stage)
{
    MyBaseApp::initialize(stage);
    if (stage == 0) {
        // Initializing members and pointers of your application goes here
        pktDelaySignal = registerSignal("MyVeinsRSUApp_app_sigPktDelay");
        receivedPktGenTimeSignal = registerSignal("MyVeinsRSUApp_app_sigReceivedPktGenTime");
        receivedPktSendTimeSignal = registerSignal("MyVeinsRSUApp_app_sigReceivedPktSendTime");
        totalReveivedWSMs =0;
        totalPacketsDelay=0.0;
        total_sent_pkts_byAllCars = 0;
        vehiclePacketCounts.clear();

        // App2 counters
        totalReveivedWSMs_app2 = 0;
        totalPacketsDelay_app2 = 0.0;
        // --- ADD THIS BLOCK FOR APP 2 ---
        psid_App2 = 2;
        serviceDescription_App2 = "Service_2";
        // Create the timer for App2.
        sendWSAEvt_App2 = new cMessage("sendWSA_App2", SEND_WSA_EVT);
        // --- END ADD ---

        //EV << "Initializing " << par("appName").stringValue() << std::endl;

    }
    else if (stage == 1) {
        // Initializing members that require initialized other modules goes here

        //findHost()->subscribe(MyMac1609_4::sigCarPktSent, this);
        getSimulation()->getSystemModule()->subscribe(MyMac1609_4::sigCarPktSent, this);

        if(sendWSA && dataOnSch)
            startService(Channel::sch1, 1 , "my service");
            // 2. Manually schedule the timer for Service_2.
            // 'wsaInterval' is inherited from DemoBaseApplLayer
            scheduleAt(simTime() + wsaInterval, sendWSAEvt_App2);
            this->sch_App2=Channel::sch1;
            EV << "RSU starting Service_2 (ID=2) on channel " << static_cast<int>(Channel::sch1) << std::endl;
    }

}

MyVeinsRSUApp::~MyVeinsRSUApp()
{
    findHost()->unsubscribe(MyMac1609_4::sigCarPktSent, this);
    cancelAndDelete(sendWSAEvt_App2);
}

void MyVeinsRSUApp::finish()
{
    MyBaseApp::finish();
    // statistics recording goes here
    //recordScalar("totalGeneratedWSMs_fromAllCars", totalGeneratedWSMs_inAllCars);
    recordScalar("totalGeneratedWSMs_fromAllCars", totalGeneratedWSMs_inAllCars);
    recordScalar("totalReceivedWSMs_fromAllCars", totalReveivedWSMs);
    recordScalar("average_delay", totalReveivedWSMs == 0? (totalGeneratedWSMs_inAllCars > 0 ? SimTime::getMaxTime() :0 ): (totalPacketsDelay*1.0) / totalReveivedWSMs);
    recordScalar("aPDR", totalGeneratedWSMs_inAllCars == 0? 0 : (totalReveivedWSMs*1.0) / totalGeneratedWSMs_inAllCars);
    recordScalar("totalSentPackets_byAllCars", total_sent_pkts_byAllCars);
    recordScalar("mPDR", total_sent_pkts_byAllCars ==0? 0 : (totalReveivedWSMs*1.0) / total_sent_pkts_byAllCars);
    //added
    recordScalar("average_delay_app2", totalReveivedWSMs_app2 == 0? (totalGeneratedWSMs_inAllCars > 0 ? SimTime::getMaxTime() :0 ): (totalPacketsDelay_app2*1.0) / totalReveivedWSMs);
        recordScalar("aPDR_app2", totalGeneratedWSMs_inAllCars == 0? 0 : (totalReveivedWSMs_app2*1.0) / totalGeneratedWSMs_inAllCars);
    // Compute JFI
        int n = vehiclePacketCounts.size();
        recordScalar("numUniqueVehicles", n);
        if (n == 0) {
            recordScalar("jfi", 0.0);
            return;
        }

        double sumR = 0.0;
        double sumR2 = 0.0;
        double T = 760.0 / 13.89;  // Time in coverage (s); adjust if accel/decel varies T

        for (const auto& pair : vehiclePacketCounts) {
            int numPkts = pair.second;
            double r = static_cast<double>(numPkts) / T;  // Throughput (pkts/s)
            sumR += r;
            sumR2 += r * r;
        }

        double meanR = sumR / n;
        double jfi = (meanR * meanR) / (sumR2 / n);
        recordScalar("jfi", jfi);
}

void MyVeinsRSUApp::onBSM(DemoSafetyMessage* bsm)
{
    MyBaseApp::onBSM(bsm);
    //this->stopService();
    // Your application has received a beacon message from another car or RSU
    // code for handling the message goes here

}

void MyVeinsRSUApp::onWSM(BaseFrame1609_4* wsm)
{
    //if(!dataOnSch && wsm->getRecipientAddress()==LAddress::L2BROADCAST() )
    //{
    //    BaseFrame1609_4* new_wsm = new BaseFrame1609_4();
   //     populateWSM(new_wsm, wsm->getSenderAddress());
    //    sendDown(new_wsm);
    //}

    simtime_t pktdelay = simTime() - wsm->getCreationTime();
    emit(pktDelaySignal, pktdelay.dbl());
    emit(receivedPktGenTimeSignal, (wsm->getCreationTime()).dbl());
    emit(receivedPktSendTimeSignal, wsm->getSentTime().dbl());
//    totalPacketsDelay= totalPacketsDelay + pktdelay;
//    totalReveivedWSMs++;
    //added for lab2
    int serviceId = wsm->getPsid(); // Assuming you set this in the car app
    if (serviceId == 1) {
        totalReveivedWSMs++;
        totalPacketsDelay += pktdelay;
    } else if (serviceId == 2) {
        totalReveivedWSMs_app2++;
        totalPacketsDelay_app2 += pktdelay;
    }
    //done
    MyBaseApp::onWSM(wsm);
    // Your application has received a data message from another car or RSU
    // code for handling the message goes here, see TraciDemo11p.cc for examples
    // Track per-vehicle count
        LAddress::L2Type senderAddr = wsm->getSenderAddress();
        if (senderAddr != LAddress::L2BROADCAST()) {  // Ignore broadcasts if any
            vehiclePacketCounts[senderAddr]++;
        }
}

void MyVeinsRSUApp::onWSA(DemoServiceAdvertisment* wsa)
{
    MyBaseApp::onWSA(wsa);
    // Your application has received a service advertisement from another car or RSU
    // code for handling the message goes here, see TraciDemo11p.cc for examples
}

void MyVeinsRSUApp::receiveSignal(cComponent* source, simsignal_t signalID,  bool obj, cObject* details)
{
    if (signalID == MyMac1609_4::sigCarPktSent)
    {
        total_sent_pkts_byAllCars++;
    }
   // else
        //MyBaseApp::receiveSignal(source,  signalID, obj,  details);
}

// --- ADD THIS ENTIRE FUNCTION ---
void MyVeinsRSUApp::handleSelfMsg(cMessage* msg)
{
    // Check if it's the timer for our custom App2
    if (msg == sendWSAEvt_App2) {
        DemoServiceAdvertisment* wsa = new DemoServiceAdvertisment();

        // --- CORRECTED BLOCK ---
                wsa->setSenderAddress(myId);
                wsa->setRecipientAddress(LAddress::L2BROADCAST());

                // Use 'this->targetChannel' to make it explicit
                wsa->setChannelNumber(static_cast<int>(this->sch_App2));
                wsa->setTargetChannel(static_cast<int>(this->sch_App2));

                wsa->setPsid(psid_App2);

                // Use .c_str() to convert std::string to const char*
                wsa->setServiceDescription(serviceDescription_App2.c_str());
                // --- END CORRECTION ---

                sendDown(wsa);

                // Reschedule this timer
                scheduleAt(simTime() + wsaInterval, sendWSAEvt_App2);
    }
    else {
        // If it's not App2's timer, let the base class handle it.
        // This will automatically handle App1's timer (sendWSAEvt)
        MyBaseApp::handleSelfMsg(msg);
    }
}
// --- END ADD ---
