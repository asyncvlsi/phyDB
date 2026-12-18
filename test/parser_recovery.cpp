#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "phydb/phydb.h"

namespace {
template <class Operation>
bool FailsWithPath(const std::string &path, Operation operation) {
  phydb::PhyDB db;
  try {
    operation(db, path);
  } catch (const std::runtime_error &error) {
    return std::string(error.what()).find(path) != std::string::npos;
  }
  std::cerr << "Unexpected success for " << path << std::endl;
  return false;
}
}  // namespace

int main() {
  auto lef = [](auto &db, const auto &name) { db.ReadLef(name); };
  auto def = [](auto &db, const auto &name) { db.ReadDef(name); };
  std::ofstream("broken.lef") << "VERSION 5.8 ;\nMACRO broken\n";
  std::ofstream("broken.def") << "VERSION 5.8 ;\nDESIGN broken ;\nCOMPONENTS x ;\n";
  if (!FailsWithPath("missing.lef", lef) || !FailsWithPath("missing.def", def) ||
      !FailsWithPath("broken.lef", lef) || !FailsWithPath("broken.def", def) ||
      !FailsWithPath("missing/placed.def", [](auto &db, const auto &path) {
        db.WriteDef(path);
      })) {
    return 1;
  }

  std::ofstream("tiny.lef") << "VERSION 5.8 ;\nUNITS\n DATABASE MICRONS 1000 ;\n"
                               "END UNITS\nEND LIBRARY\n";
  std::ofstream("tiny.def") << "VERSION 5.8 ;\nDESIGN tiny ;\n"
                               "UNITS DISTANCE MICRONS 1000 ;\n"
                               "DIEAREA ( 0 0 ) ( 2000 3000 ) ;\nEND DESIGN\n";
  for (int i = 0; i < 2; ++i) {
    phydb::PhyDB db;
    db.ReadLef("tiny.lef");
    db.ReadDef(i == 0 ? "tiny.def" : "roundtrip.def");
    if (db.GetDesignPtr()->GetName() != "tiny" ||
        db.GetDesignPtr()->GetUnitsDistanceMicrons() != 1000) {
      return 1;
    }
    if (i == 0) db.WriteDef("roundtrip.def");
  }
  return 0;
}
