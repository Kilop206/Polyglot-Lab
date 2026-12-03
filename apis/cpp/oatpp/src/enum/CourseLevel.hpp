#pragma once

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

ENUM(CourseLevel, v_int32,
	VALUE(INTRODUCTORY, 1, "Introductory"),
	VALUE(BASIC, 2, "Basic"),
	VALUE(BEGINNER, 3, "Beginner"),
	VALUE(INTERMEDIATE, 4, "Intermediate"),
	VALUE(ADVANCED, 5, "Advanced"),
	VALUE(EXPERIENCED, 6, "Experienced"),
	VALUE(FLUENT, 7, "Fluent")
)

#include OATPP_CODEGEN_END(DTO)

namespace polyglot_lab {
	using CourseLevel = ::CourseLevel;
}