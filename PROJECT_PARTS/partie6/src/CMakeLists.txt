cmake_minimum_required(VERSION 3.5)

project(Glycolysis_Inhibition_SSV_2024_FINAL)

#set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_CXX_STANDARD 14)

set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_CXX_FLAGS "-Wall -Wextra")

set(TEST_DIR "${PROJECT_SOURCE_DIR}/Tests")
set(CACHE_DIR "${PROJECT_SOURCE_DIR}/../extlib/Catch/include")


include_directories(${PROJECT_SOURCE_DIR})
include_directories(${CACHE_DIR})
include_directories(${TEST_DIR})

file(GLOB UTILITY_SOURCES
     "${PROJECT_SOURCE_DIR}/Utility/*.cpp"
     "${PROJECT_SOURCE_DIR}/Utility/*.hpp"
     "${PROJECT_SOURCE_DIR}/JSON/*.cpp"
     "${PROJECT_SOURCE_DIR}/JSON/*.hpp"
     "${PROJECT_SOURCE_DIR}/Random/*.cpp"
     "${PROJECT_SOURCE_DIR}/Random/*.hpp"
     )


file(GLOB PROJECT_SOURCES
     "${PROJECT_SOURCE_DIR}/*.cpp"
     "${PROJECT_SOURCE_DIR}/*.hpp"
      "${PROJECT_SOURCE_DIR}/Interface/*.hpp"
      "${PROJECT_SOURCE_DIR}/Stats/*.hpp"
      "${PROJECT_SOURCE_DIR}/Stats/*.cpp"
      "${PROJECT_SOURCE_DIR}/Env/*.cpp"
      "${PROJECT_SOURCE_DIR}/Env/*.hpp"
      ${UTILITY_SOURCES}
      )

file(GLOB SOURCES
     ${PROJECT_SOURCES}
)


list(REMOVE_ITEM PROJECT_SOURCES "${PROJECT_SOURCE_DIR}/main.cpp")


file (GLOB CACHE_SOURCES
  "${CACHE_DIR}/catch.hpp"
   "${TEST_DIR}/UnitTests/CheckUtility.hpp"
   "${TEST_DIR}/UnitTests/CatchTests.cpp"
   #   ${SOURCES}
   ${UTILITY_SOURCES}
    )


file(GLOB SOURCES_GFX
         ${SOURCES}
)

add_custom_target(application-run
    COMMAND ./application
    DEPENDS application
    WORKING_DIRECTORY ${CMAKE_PROJECT_DIR}
    )

# Find any version 2.X of SFML, first trying 2.5 or above (for which CMake configuration changed)
find_package(SFML 2.5 QUIET COMPONENTS graphics window system)
    if(SFML_FOUND)
      message(STATUS "Found SFML ${SFML_VERSION_MAJOR}.${SFML_VERSION_MINOR}.${SFML_VERSION_PATCH}")

      #main application:
      add_executable (application  ${TEST_DIR}/GraphicalTests/FinalApplication.cpp ${SOURCES_GFX})
      target_link_libraries(application sfml-graphics sfml-window sfml-system)

      ##Units tests:

       add_executable (jsonTest  ${TEST_DIR}/UnitTests/JSONTest.cpp ${SOURCES} ${CACHE_SOURCES})
       target_link_libraries(jsonTest sfml-graphics sfml-window sfml-system)

#       ##Vec2d
      add_executable (vec2dTest  ${TEST_DIR}/UnitTests/Vec2dTest.cpp ${SOURCES} ${CACHE_SOURCES})
     target_link_libraries(vec2dTest sfml-graphics sfml-window sfml-system)

#        ##CircularBody
       add_executable (circularBodyTest  ${TEST_DIR}/UnitTests/CircularBodyTest.cpp ${SOURCES} ${CACHE_SOURCES})
       target_link_libraries(circularBodyTest sfml-graphics sfml-window sfml-system)

#       ##Substance
    add_executable (substanceTest  ${TEST_DIR}/UnitTests/SubstanceTest.cpp ${SOURCES} ${CACHE_SOURCES})
     target_link_libraries(substanceTest sfml-graphics sfml-window sfml-system)

#      ##Consumable
    add_executable (consumableTest  ${TEST_DIR}/UnitTests/ConsumableTest.cpp ${SOURCES} ${CACHE_SOURCES})
    target_link_libraries(consumableTest sfml-graphics sfml-window sfml-system)

#      ##CellsLayer
#    add_executable (cellsLayerTest  ${TEST_DIR}/UnitTests/CellsLayerTest.cpp ${SOURCES} ${CACHE_SOURCES})
#   target_link_libraries(cellsLayerTest sfml-graphics sfml-window sfml-system)

   ##Blood Cell
    add_executable (bloodCellTest  ${TEST_DIR}/UnitTests/BloodCellTest.cpp ${SOURCES} ${CACHE_SOURCES})
    target_link_libraries(bloodCellTest sfml-graphics sfml-window sfml-system)

    ##CageTest
     add_executable (cageTest  ${TEST_DIR}/UnitTests/CageTest.cpp ${SOURCES} ${CACHE_SOURCES})
     target_link_libraries(cageTest sfml-graphics sfml-window sfml-system)

     ##CageTest (with animal)
      add_executable (cageTestWithAnimal  ${TEST_DIR}/UnitTests/CageTestWithAnimal.cpp ${SOURCES} ${CACHE_SOURCES})
      target_link_libraries(cageTestWithAnimal sfml-graphics sfml-window sfml-system)

        ### Graphical tests:
        ## Lab
         add_executable (labTest  ${TEST_DIR}/GraphicalTests/LabTest.cpp ${SOURCES_GFX})
         target_link_libraries(labTest sfml-graphics sfml-window sfml-system)

#	 ## Liver
        add_executable (organTest  ${TEST_DIR}/GraphicalTests/OrganTest.cpp ${SOURCES_GFX})
        target_link_libraries(organTest sfml-graphics sfml-window sfml-system)

#        ## Blood system
        add_executable (bloodSystemTest  ${TEST_DIR}/GraphicalTests/BloodSystemTest.cpp ${SOURCES_GFX})
       target_link_libraries(bloodSystemTest sfml-graphics sfml-window sfml-system)

#       	## DiffusionTest
        add_executable (diffusionTest  ${TEST_DIR}/GraphicalTests/DiffusionTest.cpp ${SOURCES_GFX})
      target_link_libraries(diffusionTest sfml-graphics sfml-window sfml-system)

#       ## Organ drawing
      add_executable (drawOrganTest  ${TEST_DIR}/GraphicalTests/DrawOrganTest.cpp ${SOURCES_GFX})
      target_link_libraries(drawOrganTest sfml-graphics sfml-window sfml-system)

    else()
        set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake_modules" ${CMAKE_MODULE_PATH})
        find_package(SFML 2 COMPONENTS graphics window system)
        if(SFML_FOUND)

            message(STATUS "SFML_INCLUDE_DIR : ${SFML_INCLUDE_DIR}")
            message(STATUS "SFML_LIBRARIES   : ${SFML_LIBRARIES}")
            message(STATUS "SFML_DEPENDENCIES: ${SFML_DEPENDENCIES}")

            include_directories(${SFML_INCLUDE_DIR})

            #main application:
#            add_executable(application ${TEST_DIR}/GraphicalTests/FinalApplication.cpp ${SOURCES_GFX})
#            target_link_libraries(application ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#	    ##Units tests:
#	     ## JSON parser
#             add_executable (jsonTest ${TEST_DIR}/UnitTests/JSONTest.cpp ${SOURCES} ${CACHE_SOURCES})
#             target_link_libraries(jsonTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#             ## Vec2d
#             add_executable (vec2dTest ${TEST_DIR}/UnitTests/Vec2dTest.cpp ${SOURCES} ${CACHE_SOURCES})
#             target_link_libraries(vec2dTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#              ## CircularBody
#              add_executable (circularBodyTest ${TEST_DIR}/UnitTests/CircularBodyTest.cpp ${SOURCES} ${CACHE_SOURCES})
#              target_link_libraries(circularBodyTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#              ## Substance
#               add_executable (substanceTest  ${TEST_DIR}/UnitTests/SubstanceTest.cpp ${SOURCES} ${CACHE_SOURCES})
#              target_link_libraries(substanceTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#              ## Consumable
#           add_executable (consumableTest  ${TEST_DIR}/UnitTests/ConsumableTest.cpp ${SOURCES} ${CACHE_SOURCES})
#              target_link_libraries(consumableTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#              ## CellsLayer
#                 add_executable (cellsLayerTest  ${TEST_DIR}/UnitTests/CellsLayerTest.cpp ${SOURCES} ${CACHE_SOURCES})
#              target_link_libraries(cellsLayerTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#	       ##bloodCell
#               add_executable (bloodCellTest  ${TEST_DIR}/UnitTests/BloodCellTest.cpp ${SOURCES} ${CACHE_SOURCES})
#                target_link_libraries(bloodCellTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#	       ##Cage Test
#               add_executable (cageTest  ${TEST_DIR}/UnitTests/CageTest.cpp ${SOURCES} ${CACHE_SOURCES})
#                target_link_libraries(cageTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#	       ##Cage Test (with animals)
#               add_executable (cageTestWithAnimal  ${TEST_DIR}/UnitTests/CageTestWithAnimal.cpp ${SOURCES} ${CACHE_SOURCES})
#                target_link_libraries(cageTestWithAnimal ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#	      ##Graphical tests:
#              ## Lab
#                 add_executable (labTest  ${TEST_DIR}/GraphicalTests/LabTest.cpp ${SOURCES_GFX})
#               target_link_libraries(labTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})
#	     ## Liver
#             add_executable (organTest  ${TEST_DIR}/GraphicalTests/OrganTest.cpp ${SOURCES_GFX})
#              target_link_libraries(organTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#                  ## Blood system
#        add_executable (bloodSystemTest  ${TEST_DIR}/GraphicalTests/BloodSystemTest.cpp ${SOURCES_GFX})
#               target_link_libraries(bloodSystemTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#	      	## DiffusionTest
        add_executable (diffusionTest  ${TEST_DIR}/GraphicalTests/DiffusionTest.cpp ${SOURCES_GFX})
              target_link_libraries(diffusionTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

#                ## Organ drawing
#                add_executable (drawOrganTest  ${TEST_DIR}/GraphicalTests/DrawOrganTest.cpp ${SOURCES_GFX})
#              target_link_libraries(drawOrganTest ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})

        else()
            message(STATUS "SFML NOT FOUND ! ")
        endif() ## SFML 2
endif() ## SFML 2.5
