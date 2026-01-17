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

#include "MyVeinsCarApp.h"
#include "MyVeinsRSUApp.h"

using namespace veins;

Define_Module(veins::MyVeinsCarApp);

const simsignal_t MyVeinsCarApp::generatedPktSignal = registerSignal("MyVeinsCarApp_app_sigPktGenTime");

void MyVeinsCarApp::initialize(int stage)
{
    MyBaseApp::initialize(stage);
    if (stage == 0) {
        // Initializing members and pointers of your application goes here
        // --- NEW INITIALIZATION LOGIC ---

                // Read and store the non-volatile user priority parameters
                up1 = par("up1").intValue();
                up2 = par("up2").intValue();
                // Note: wsmInterval_app1 and wsmInterval_app2 are volatile,
                // so they will be read in onWSA() and handleSelfMsg()

                // Create the timer messages for each application
                // We use MyBaseApp::SEND_WSM_EVT from MyBaseApp.h
                sendWSMEvt = new cMessage("sendWSM", SEND_WSM_EVT);

                // Use a different kind for App2 to distinguish them in handleSelfMsg
                // You may need to add SEND_WSM_EVT_APP2 to the enum in MyBaseApp.h
                sendWSMEvt_App2 = new cMessage("sendWSM_App2", SEND_WSM_EVT_APP2 + 1);

                // Set subscription flags to false
                isSubscribedToApp1 = false;
                isSubscribedToApp2 = false;

                // --- End of new logic ---
        subscribedServiceSenderMAC = LAddress::L2BROADCAST();//9;


        EV << "MyVeinsCarApp Initializing stage 0" << std::endl;
        enterTime = simTime();
        leaveTime = SimTime::getMaxTime();
        numSentPackets = 0;
    }
    else if (stage == 1) {
        //changed for lab2
//       if (!dataOnSch)
//        {
//           wsmInterval =  simtime_t(par("wsmInterval").doubleValue(), SIMTIME_US);
//           //EV << "wsmInterval = " << wsmInterval << std::endl;
//            scheduleAt(simTime() + (wsmInterval), sendWSMEvt);
//        }
        //done

        // Initializing members that require initialized other modules goes here
       //traciVehicle->setSpeedMode(0x1f);
       //traciVehicle->setSpeed(30);
    }
}

void MyVeinsCarApp::finish()
{
    MyBaseApp::finish();
    // statistics recording goes here
//    recordScalar("totalGenneratedPacketsByAllCars", gen_pkts_count);
    // If the node left simulation early, compute its active duration
    leaveTime = simTime();

        // Compute duration
        simtime_t duration = leaveTime - enterTime;

       // Throughput: packets per second
       double throughput = (duration.dbl() > 0) ? numSentPackets / duration.dbl() : 0.0;

       // Record to scalar file for later fairness analysis
       recordScalar("vehicleThroughput", throughput);

       // Optional: record total packets as well
       recordScalar("numSentPackets", numSentPackets);
}

void MyVeinsCarApp::onBSM(DemoSafetyMessage* bsm)
{
    MyBaseApp::onBSM(bsm);
    // Your application has received a beacon message from another car or RSU
    // code for handling the message goes here
    /*if (hasStopped == false)
    {
        traciVehicle->setSpeedMode(0x1f);
        traciVehicle->setSpeed(0);
        hasStopped = true;
    }
    else
    {
        traciVehicle->setSpeedMode(0x1f);
        traciVehicle->setSpeed(20);
        hasStopped =false;
    }*/
}

void MyVeinsCarApp::onWSM(BaseFrame1609_4* wsm)
{

   // if(wsm->getRecipientAddress()!=LAddress::L2BROADCAST())
    //{
   //     subscribedServiceSenderMAC = wsm->getSenderAddress();
    //}
    MyBaseApp::onWSM(wsm);
    // Your application has received a data message from another car or RSU
    // code for handling the message goes here, see TraciDemo11p.cc for examples
}

void MyVeinsCarApp::onWSA(DemoServiceAdvertisment* wsa)
{
    // Your application has received a service advertisement from another car or RSU
    // code for handling the message goes here, see TraciDemo11p.cc for examples
    int temp_currentSubscribedServiceId = currentSubscribedServiceId;
    if (currentSubscribedServiceId == -1)
    {
        //if(dataOnSch)
        mac->changeServiceChannel(static_cast<Channel>(wsa->getTargetChannel()));
        currentSubscribedServiceId = wsa->getPsid();
        //EV << "The service ad is received from "<< wsa->getSenderAddress() <<" with service ID= "<<  wsa->getPsid() << ", service channel is "<< wsa->getTargetChannel() << ", service description is "<< wsa->getServiceDescription()<< std::endl;
    }
    else if (currentSubscribedServiceId != wsa->getPsid())
    {
        stopService();
        //if(dataOnSch)
        mac->changeServiceChannel(static_cast<Channel>(wsa->getTargetChannel()));
        currentSubscribedServiceId = wsa->getPsid();
        //EV << "switching to a new service, A new service ad is received from "<< wsa->getSenderAddress() <<" with service ID= "<<  wsa->getPsid() << ", service channel is "<< wsa->getTargetChannel() << ", service description is "<< wsa->getServiceDescription()<< std::endl;

    }
    else
    {
        //EV << "a new service ad for the same service is received"<< std::endl;
    }
    //added for lab2
    int psid = wsa->getPsid();

        if (psid == 1 && !sendWSMEvt->isScheduled()) {
            isSubscribedToApp1 = true;
            wsmInterval = simtime_t(par("wsmInterval").doubleValue(), SIMTIME_US);
            scheduleAt(simTime() + wsmInterval, sendWSMEvt);
        }
        else if (psid == 2 && !sendWSMEvt_App2->isScheduled()) {
            isSubscribedToApp2 = true;
            wsmInterval_app2 = simtime_t(par("wsmInterval_app2").doubleValue(), SIMTIME_US);
            scheduleAt(simTime() + wsmInterval_app2, sendWSMEvt_App2);
        }

    //done
}


void MyVeinsCarApp::handlePositionUpdate(cObject* obj)
{
    MyBaseApp::handlePositionUpdate(obj);
    // the vehicle has moved. Code that reacts to new positions goes here.
    // member variables such as currentPosition and currentSpeed are updated in the parent class
}

void MyVeinsCarApp::handleSelfMsg(cMessage* msg)
{
//changed for lab2
//    if (msg->getKind() == SEND_WSM_EVT)
//        prepareAppMessage();
//    else
//        MyBaseApp::handleSelfMsg(msg);
//done
    // this method is for self messages (mostly timers)
    // it is important to call the MyBaseApp function for BSM and WSM transmission
    //added for lab2
    if (msg == sendWSMEvt) {
            wsmInterval = simtime_t(par("wsmInterval").doubleValue(), SIMTIME_US);
            prepareAppMessage(1, up1); // Pass App1 info
            scheduleAt(simTime() + wsmInterval, sendWSMEvt);
        }
    else if (msg == sendWSMEvt_App2) {
        wsmInterval_app2 = simtime_t(par("wsmInterval_app2").doubleValue(), SIMTIME_US);
        prepareAppMessage(2, up2); // Pass App2 info
        scheduleAt(simTime() + wsmInterval_app2, sendWSMEvt_App2);
    }
    else {
        MyBaseApp::handleSelfMsg(msg);
    }
}
//changde for lab2
//void MyVeinsCarApp::prepareAppMessage()
//{
//    BaseFrame1609_4* wsm = new BaseFrame1609_4();
//    populateWSM(wsm, dataOnSch? LAddress::L2BROADCAST():subscribedServiceSenderMAC);
//    //EV << "emitting the signal " << generatedPktSignal << std::endl;
//    //lab2
//    wsm->setUserPriority(userPriority); // SETS THE UP!
//        wsm->setPsid(appId); // SETS THE ID FOR RSU STATISTICS!
//        //done
//    emit(generatedPktSignal, (wsm->getCreationTime()).dbl() );
//    totalGeneratedWSMs_inAllCars++;
//    sendDown(wsm);
//
//    // Increment sent packet counter for throughput measurement
//    numSentPackets++;
//
//    simtime_t nextWSM = simTime();
//    //simtime_t wsmInterval = SimTime(50, SIMTIME_MS);
//
//    wsmInterval = simtime_t(par("wsmInterval").doubleValue(), SIMTIME_US);
//    //EV << "wsmInterval = " << wsmInterval << std::endl;
//    nextWSM = simTime() + wsmInterval;
//    scheduleAt(nextWSM, sendWSMEvt);
//}

void MyVeinsCarApp::prepareAppMessage(int appId, int userPriority)
{
    BaseFrame1609_4* wsm = new BaseFrame1609_4();
    populateWSM(wsm, dataOnSch? LAddress::L2BROADCAST():subscribedServiceSenderMAC);
    //EV << "emitting the signal " << generatedPktSignal << std::endl;
    //lab2
    wsm->setUserPriority(userPriority); // SETS THE UP!
        wsm->setPsid(appId); // SETS THE ID FOR RSU STATISTICS!
        //done
    emit(generatedPktSignal, (wsm->getCreationTime()).dbl() );
    totalGeneratedWSMs_inAllCars++;
    sendDown(wsm);

    // Increment sent packet counter for throughput measurement
    numSentPackets++;
//changed for lab2
//    simtime_t nextWSM = simTime();
//    //simtime_t wsmInterval = SimTime(50, SIMTIME_MS);
//
//    wsmInterval = simtime_t(par("wsmInterval").doubleValue(), SIMTIME_US);
//    //EV << "wsmInterval = " << wsmInterval << std::endl;
//    nextWSM = simTime() + wsmInterval;
//    scheduleAt(nextWSM, sendWSMEvt);
}
//done

MyVeinsCarApp::~MyVeinsCarApp()
{
    cancelAndDelete(sendWSMEvt);
    cancelAndDelete(sendWSMEvt_App2);
}

