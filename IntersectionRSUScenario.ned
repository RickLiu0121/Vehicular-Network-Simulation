//
// Intersection RSU Scenario Network
//
// This network represents an intersection with two crossing roads,
// each with 2 lanes in both directions. An RSU is placed at the 
// intersection center with 300m communication range.
//

package org.car2x.veins.nodes;

import org.car2x.veins.base.connectionManager.ConnectionManager;
import org.car2x.veins.base.modules.BaseWorldUtility;
import org.car2x.veins.modules.mobility.traci.TraCIScenarioManager*;
import org.car2x.veins.modules.obstacle.ObstacleControl;
import org.car2x.veins.modules.world.annotations.AnnotationManager;
import org.car2x.veins.nodes.Car;
import org.car2x.veins.nodes.RSU;

network IntersectionRSUScenario
{
    parameters:
        @display("bgb=2000,2000");
        @display("bgi=background/terrain,s");
        double playgroundSizeX @unit(m) = default(2100m);
        double playgroundSizeY @unit(m) = default(2100m);
        double playgroundSizeZ @unit(m) = default(50m);
        
        // Number of vehicles to maintain constant
        int numVehicles = default(20);
        
        // RSU parameters
        int numRsu = default(1);
        
    submodules:
        obstacles: ObstacleControl {
            @display("p=240,50");
        }
        annotations: AnnotationManager {
            @display("p=260,50");
        }
        connectionManager: ConnectionManager {
            parameters:
                @display("p=150,50;i=abstract/multicast");
        }
        world: BaseWorldUtility {
            parameters:
                playgroundSizeX = playgroundSizeX;
                playgroundSizeY = playgroundSizeY;
                playgroundSizeZ = playgroundSizeZ;
                @display("p=30,50;i=misc/globe");
        }
        manager: TraCIScenarioManager {
            parameters:
                @display("p=512,128");
                // Update the launchConfig to use our intersection files
                launchConfig = xmldoc("intersection_launchd.xml");
                
                // Configure vehicle insertion to maintain constant count
                moduleType = default("org.car2x.veins.nodes.Car");
                moduleName = default("vehicle");
                moduleDisplayString = default("i=veins/node/car;is=vs");
                
                // Communication range for V2X
                connectionRadius = default(300m);
                
                // Set the number of vehicles
                numVehicles = numVehicles;
                
                // Vehicle reinsertion parameters
                autoShutdown = default(false);
                seed = default(0);
        }
        
        // Single RSU at intersection center
        rsu[numRsu]: RSU {
            parameters:
                @display("p=1000,1000;i=veins/sign/yellowdiamond;is=vs");
                // Position at intersection center (converted to OMNeT++ coordinates)
                mobility.x = 1000;
                mobility.y = 1000;
                mobility.z = 3;
        }
        
        // Dynamic vehicles managed by TraCI
        vehicle[*]: Car {
            parameters:
                @display("i=veins/node/car;is=vs");
        }
}
