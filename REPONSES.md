# Programmation Orientée-objets (SV)

## REPONSES du groupe 6 (Alexandre Flusin, Milo Sanders)

*************************************************
## Part 1 (Q1.1 - Q1.6)
*************************************************
Q1.1 In order two avoid code duplication while overloading the operators, we can make use of the methods isColliding and isPointInside

*************************************************
Q1.2 Since there is no need to access the attributes of circularBody we can use external overload

*************************************************
Q1.3 The methods isColliding, isPoint inside and overloading of the operators | and > do not modify the arguments of the class and duplicating the arguments is useless and memory inefficient

*************************************************
Q1.4 The methods isColliding and isPoint inside can be declared const because they do not modify the attributes of the class

*************************************************
Q1.5 The overloading of the operators+=,-+,==.!= can have their arguments passed by constant referance because they do not modify the argument and making a temporary copy of those arguments wouldnt be efficient

*************************************************
Q1.6 All the get functions (getFractVGEF(), double getFractGlucose(), getFractInhibitor(), getTotalConcentration()) can be declared constant because they do not modify the attributes. Also, the methods display and the oveload of the [] can be declared const for the same reason

*************************************************
## Part 2.1 (Q2.1 - Q2.3)
*************************************************
Q2.1 The cages are dynamically allocated through pointers so we need to use delete when destroying cages to avoid memory leaks.

*************************************************
Q2.2 In order to forbid the copying of a lab we must delete the Copy Constructor.

*************************************************
Q2.3 It is better to write the code to draw a cage in the cage class because then we can use the code directly with an instance of class instead of needing an additional class (better modulatity)

*************************************************
## Part 2.2 (Q2.4 - Q2.9)
*************************************************
Q2.4 If the pointer on Food or Animal is nullptr, then the function won’t access to any object which would result in a crash.

The drawOn function in the Lab class needs to be updated by calling drawOn for hamsters and pellets. Again, it is necessary to check if the pointer on hamster and pellets is not nullptr to avoid methods accessing 

*************************************************
Q2.5
The memory that the pointers are pointing to needs to be disallocated first (if the pointer is not already nullptr). It is then good practise to reset the pointers to nullptr so that invalid memory can’t be accessed.

*************************************************
Q2.6
The Hamster and Pellets are contained within the Lab, they thus have to be destroyed if the Lab is destroyed. Therefore, an explicit destructor has to be provided to Lab to disallocate the memory for Hamster and Pellets. However, we later use unique pointers in the vector of entities. As unique pointers automatically disallocate memory, no explicit destructor needs to be defined.

*************************************************
Q2.7
drawOn is defined in the entity class. As hamster and pellets are entities, they will inherit the drawOn method and will both be able to display their energy levels.

*************************************************
Q2.8
In the update method of Lab, the update methods of pellets and hamsters will have to be called, which will make them age.

*************************************************
Q2.9
The method needs to be virtual so that the hamster class can override it and have another longevity than the default one for entities.

*************************************************
## Part 3.1 (Q3.1 - Q3.9)
*************************************************
Q3.1 The & symbol gives us a reference to the objects in the vector of entities and that way we can access and modify the original pointers in the vector instead of working on copies which might lead to mistakes

*************************************************
Q3.2 A collection of pointers is used first in order to use memory more efficiently and avoid unnecessary copies and also in order to employ polymorphism and add pointers to both hamsters and pellets in a single vector.

*************************************************
Q3.3 In order to avoid code duplication we can define a drawOn method in the entity class and then define a virtual debug function that we define later differently in each of the classes Hamster and Pellets

*************************************************
Q3.4 At the end of their life we must delete the smart pointers with release in order to avoid memory leaks and set the pointer to nullptr to avoid unpredictable behavior (We iterate over entities_ to find the dead entities and release them)

*************************************************
Q3.5 getCenter needs to return the center of the Entity (its position)

*************************************************
Q3.6 We could make in sort that every entity possesses an instance of circular body that we could position wherether we wanted relative to the position of the entity and check whether those bodies collided when there is a collision, 
this method is more demands an additional argument, a lot of additional methods and more consideration of what a collision between two entities looks like

*************************************************
Q3.7 This question seems to be missing in the imnstructions.

************************************************
Q3.8 The method canBeConfinedIn should be polymorphic because we expect different answers based on different subclasses of entity

************************************************
Q3.9 The method to adjust the position of an entity should be in the entity class that way we do not need to find both the entity and cage but directly change the position when a particular entity is created

************************************************
## Part 3.2 (Q3.10 - Q3.13)
*************************************************
Q3.10 The move method of animal is called in the WANDERING state. The move method uses the speed attribute of animal, which has to be defined when an animal is created. Thus each subclass of animal will havge to provide a max speed

*************************************************
Q3.11 The animal ages independently of it’s current state, as the code that performs this task is only called once at the top of the update function of animal.

*************************************************
Q3.12 In the move method of animal, the new position is calculated. If that new position is still inside the cage the position will be updated as planned. Otherwise, if the animal is outside of the cage in which it is contained, the angle is reversed and the position gets updated.

*************************************************
Q3.13 The getMaxSpeed method verifies if the animal’s energy is under the minimum ([animal][min][energy]). If that’s the case, the pure virtual method getMinSpeed is called (in Hamster, this speed is one quarter of it’s max speed)

*************************************************
## Part 3.3 (Q3.14 - Q3.19)
*************************************************
Q3.14 Testing the type of objects at runtime us potentially harmful because it is (according to the internet) very inefficient and is a sign of a default in the hierarchy and the implementation of polymorphism

*************************************************
Q3.15 That way there is no need to recompile every time the we want to change the mass and also it allows all instances to always have the same mass

*************************************************
Q3.16 In order to allow the consumption of food by an animal the implementation that we opted for is 	         
void Feeding();
virtual double mouthfulenergy() = 0;
void absorbing();
In animal
Mouthful gives the energy it intakes in a mouthful and is defined in Hamster. absorbing adds the energy that is absorbed (different from energy intake) and adds it to the energy level. Feeding is absorbing followed by reducing the energy of the pellet that is being eaten by the quantity given in mouthful.

*************************************************
Q3.17 To avoid sharing the vector of entities the implementation we chose is to add an attribute in Entities of type Entity* named closestpellet that is by default a nullptr, then create a method findclosestPellet in Lab that searches for every hamster in entities among the pellets in the cage of the hamster which is the closest pellet and adds a pointer to that pellet in the closestpellet attribute of the Hamster, if there are no pellets it is set to the nullptr. 

*************************************************
Q3.18 We implement updateState in this way. If there is a  pellet and the hamster is not satiated and not feeding we set the state to targeting food and when it collides with the pellet we set the state to feeding. If it is satiated we reset the speed (in case it was modified while targeting food we reset the speed (in case it was modified while targeting food) and state is set to wondering. If there is no pellet we reset the speed state and state is set to wandering.

*************************************************
Q3.19 Only entity needs to inherit from both drawable and updatable because animal and pellets inherit from entity.

*************************************************
Q4.1 Create a polymorphic method bool typeofent that returns true if animal false if pellet

*************************************************
Q4.2 We wish every subclass to generate the organ in the same fashion so we do not want generate() to be redfefined

*************************************************
Q4.3 We create methods in animal updateOrgan()  and drawOrgan(target) that when called update and draw the organ and then we call these functions in the methods in Lab sincer we have access to the animal, that way we dont need getOrgan().

*************************************************
Q4.4 The constructor of CellsLayer must invoke the constructor of ECMCell with the value this as the argument

*************************************************
Q4.5 Cell destructor must delete the substance because we have a pointer to it

*************************************************
Q4.6 The CellsLayer destructor must delete every the different cells (but not the organ not up to it to destroy it) this way we avoid memory leaks

*************************************************
Q4.7 In order to code CellsLayer::updateSubstance we need to create a method updateSubstance in ECMcell

*************************************************
Q4.8 We need a method getSubIdQuant(id) in the Cell class that returns the quantity of the substance specified by id in the substance of Cell

*************************************************
Q4.9 We need a method Cell::takeFrom(SubstanceId id,Cell* cell,double fraction)

*************************************************
Q4.10 We need a method Cell::takeFrom(SubstanceId id,Cell* cell,double fraction)
[Question Q4.10] Quelle(s) retouche(s) devez vous apporter à à setBlood et setOrganCell pour que le changement de contenu d'un CellsLayer se répercute correctement sur sa représentation graphique ? Pourquoi setECM n'a t-il a priori pas besoin de retouches de son côté ?

*************************************************
Q5.1 We need to code a method that checks the condition bool Organ::isWithinTheConfines(const CellCoord& coord) and a function setOrganCell that sets an adds an new organcell to a cellslayer

*************************************************
Q5.2 Create a method isOutofLuck that returns true if the energy is less than zero and in the update function of CellsLayer, if thereis an organcell and that organcell is out of luck delete the organcell and set the attribut to nullptr

************************************************
Q5.3 From BloodCell, we call takefromCell and updateCellsLayerAt. The first subtracts the substance from the blood cell, and the second adds it to the selected ECM cell by using a function of the same name that appears in cell, cellsLayer, and Organ. The one in Organ finally calls takeFromBloodCellToECMCell of cellsLayer

*************************************************
Q6.1 We use methods such as getDelta, which is called in setSub (called in BloodCell to reinitialise substance values of blood cell)
Get delta calls a function of the same name in cellsLayer which itself calls the function of the same name of organ, which contains the actual implementation
This ensures we don't use getters for organ or cellsLayer, which would break encapsulation. Note that this is also the case for substance diffusion fucntions such as updateCellsLayerAt.

*************************************************
Q6.2 Virtual getFractUptake(),bool canDivide(),ATPSynthesis

*************************************************
Q6.3 void Lab::setCancerAt(const Vec2d& pos) a besoin d une methode void Organ::setCancerAt(const Vec2d& Pos) dans organ et setCancer dans CellsLayer

*************************************************
Q6.4 We need to add a organCancerVertexes_ and to modify the Organ::updateRepresentationAt(const CellCoord& cll) method so that if the cellslayer @coord has a TumorialCell (hasCancer method in CellsLayer) then blood cell transparent, organ cell transparent and cancer cell visible

*************************************************
Q6.5 We create a method that returns the rate of energy production of the KrebsCycle and one that returns the rate of energy production of the GlycolysisCycle where every constant is called through virtual methods that adapt automatically to TumoralCells and OrganCells and returns 

*************************************************
Q6.6 We introduce a series of methods void updateCellsLayerAt(const CellCoord& pos, const Substance& diffusedSubst);
    bool isWithinTheConfines(const CellCoord& coord) const;
    void setOrganAt(const CellCoord& Pos);
    void setCancerAtCoord(const CellCoord& Pos); in cellsLayer that call the equivalent methods in organ (cellsLayer has access to Organ*) and the same methods in Cell that calls the functions in CellsLayer (Cell has access to CellsLayer*)
