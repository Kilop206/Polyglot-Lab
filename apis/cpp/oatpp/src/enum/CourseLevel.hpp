#pragma once

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

ENUM(NomeDoEnum, TipoInteiroBase,
  VALUE(INTRODUTORY, 1, "Introdutory"),
  VALUE(BASIC, 2, "Basic"),
  VALUE(BEGINNER, 3, "Beginner"),
  VALUE(INTERMEDIATE, 4, "Intermediate"),
  VALUE(ADVANCED, 5, "Advanced"),
  VALUE(EXPERIENT, 6, "Experient"),
  VALUE(FLUENT, 7, "Fluent"),
)

#include OATPP_CODEGEN_END(DTO)