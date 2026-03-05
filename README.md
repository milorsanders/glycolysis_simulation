# Programmaton Orientée-objets (SV)

## Readme du groupe 6 (Alexandre Flusin, Milo Sanders)

For the CMake file in Part 6 we have uncommented only FinalApplication. All other tests are commented. Please uncomment in CMake in order to test.

Implementation choices:
We tried to follow the suggested implementation as rigorously as we could. Therefore, we have a limited number of personal choices to document.

We used the version of Substance.[hpp][cpp] that was handed to us (we are pretty sure our version works too but just to be sure)

-Closest Pellet:

Detection of closest pellet: We iterate over every entity in entities and if it is a hamster we find the pellet with the closest distance to the hamster that is also within the cage. We give entity an attribut closestpellet that we initialize to nullptr so that the hamster can be made aware of the closest pellet (for pellets it will just stay a nullptr).
The lab gives the pointer to the closest pellet to the hamster.

-Detection of collisions with walls:

Also we gave the entity knowledge of the cage it is in by giving it an attribut cage that it uses for collisions

-Choise of position where tumoralCell or CancerCell should expand:

In order to expand we created a method ListofNeighbors that returns a vector of the positions of all the neighboring celslayers in which it can expand. Then we created a method target that selects a random position in the vector thanks to the rand()% function.

Changes to json:

With the initial values theorgan  froze immediately and therefore we changed the values in the json files.
TumoralCells positionned too far from blood vessels die usually before spreading so in order to have a cancer that spreads it is better to place them near one..
(Use app.json for best results , with the values in app2.json the division of cells freezes)



We changed the values to :
for the labsize:

"lab":{
         "size":1800,
          "initial nb boxes" : 1,
          "min box size" : 300,
         "texture":"sand2.png",
          "debug texture":"lab1.png",
          "fence" : "wood.png"
      },

for the Hamster:

"animal":{
         "random walk low energy":false,
         "meal retention":0.7,
         "feed time":0.4,
         "base consumption" : 0.005,
         "min energy" : 5,
        "idle":{
            "min":3,
            "max":5,
            "probability":0.001
        },
        "satiety":{
            "min":400,
            "max":500
        },
        "rotation delay": 0.08,
        "hamster":{
            "mass":0.2,
            "size":180,
            "longevity":40000,
            "max speed":200,
            "view":{
               "range":6.283185307,
               "distance":250
            },
            "energy":{
               "initial":200,
               "loss factor":0.01,
               "bite":2
            },

for OrganCell and TumoralCell
 
 "healthy": {
              "fract uptake" : 0.5,
              "time next division" : 10,
              "range next division" : 5,
              "km glycolysis" : 20,
              "km max glycolysis" : 360,
              "km krebs" : 100,
              "km max krebs" : 540,
              "decay atp" : 70,
              "division cost" : 0.5,
              "division radius" : 2,
              "division energy" : 7,
              "glucose usage"   : 0.4
          },
          "cancer": {
              "fract uptake" : 0.5,
              "time next division" : 15,
              "range next division" : 4,
              "km glycolysis" : 110,
              "km max glycolysis" : 600,
              "division energy" : 4,
              "glucose usage"   : 0.01
          },
 
 
