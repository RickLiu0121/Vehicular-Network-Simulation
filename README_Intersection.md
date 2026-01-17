# Intersection Scenario Files for SUMO and Veins

This set of files creates a SUMO traffic scenario with two intersecting roads controlled by all-way stop signs, as specified in your requirements.

## Scenario Characteristics:
- **Layout**: Two perpendicular roads forming a cross (+) intersection
- **Lanes**: 2 lanes in each direction on both roads
- **Length**: Each road extends 1km from the intersection center
- **Speed**: Average vehicle speed of 13.89 m/s (50 km/h)
- **Control**: All-way stop signs at the intersection
- **RSU**: Positioned at the intersection center (coordinates 1000,1000)
- **Communication Range**: 300 meters
- **Vehicle Management**: Maintains constant vehicle count through respawning

## Files Created:

### SUMO Network Files:
1. **intersection.nod.xml** - Node definitions (intersection + 4 endpoints)
2. **intersection.edg.xml** - Edge (road) definitions
3. **intersection.typ.xml** - Road type definitions
4. **intersection_net.xml** - Complete network file (the main network file)

### SUMO Configuration Files:
5. **intersection_rou.xml** - Vehicle routes and flows
   - Defines 12 routes (3 from each direction)
   - Probability-based flows to maintain traffic
   
6. **intersection_add.xml** - Additional elements
   - RSU positioning at (1000, 1000)
   - Coverage area visualization
   
7. **intersection_launchd.xml** - Launch configuration
   - Vehicle respawn parameters
   - Maintains constant vehicle count
   
8. **intersection.sumocfg** - Main SUMO configuration
   - Ties all components together
   - Sets simulation parameters

### OMNeT++ Files:
9. **IntersectionRSUScenario.ned** - Network definition for Veins
   - Configures the RSU at intersection
   - Sets up TraCI connection
   - Manages dynamic vehicle creation

## Usage Instructions:

### For SUMO standalone testing:
```bash
sumo-gui -c intersection.sumocfg
```

### For Veins/OMNeT++ simulation:
1. Place all files in your Veins project directory
2. Update your omnetpp.ini to use IntersectionRSUScenario network
3. Configure the TraCI connection to use intersection_launchd.xml
4. Run the simulation

### Key Parameters to Adjust:

- **Vehicle Count**: Change `max-num-vehicles` in intersection.sumocfg
- **Flow Rates**: Adjust `probability` values in intersection_rou.xml
- **Communication Range**: Modify radius values in intersection_add.xml
- **Simulation Duration**: Change `end` value in intersection.sumocfg

### Notes:
- The coordinate system uses (1000, 1000) as the intersection center
- All-way stop signs ensure vehicles from all directions must stop
- Vehicle respawning maintains constant network load
- Adjust flow probabilities to control traffic density

## Integration with Your Existing Code:
Your RSU app (MyVeinsRSUApp) will work with this scenario. The RSU will:
- Send WSA1 and WSA2 advertisements
- Receive WSMs from vehicles within 300m range
- Track packet delivery and delays
