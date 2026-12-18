# The example programs require caller-supplied design files.
add_executable(PhyDB_test test.cpp)
target_link_libraries(PhyDB_test PRIVATE phydb)
add_executable(parser_test test_parser.cpp)
target_link_libraries(parser_test PRIVATE phydb)

if(PHYDB_USE_GALOIS)
  add_executable(phydb_act_adaptor_test test_act_adaptor.cpp)
  target_link_libraries(phydb_act_adaptor_test PRIVATE phydb)
  add_test(NAME phydb_act_adaptor_test COMMAND phydb_act_adaptor_test)
endif()

add_executable(phydb_parser_recovery parser_recovery.cpp)
target_link_libraries(phydb_parser_recovery PRIVATE phydb)
add_test(NAME phydb_parser_recovery COMMAND phydb_parser_recovery)
