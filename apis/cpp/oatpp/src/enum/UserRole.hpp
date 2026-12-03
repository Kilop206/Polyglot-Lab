#pragma once

#include "oatpp/macro/codegen.hpp"
#include "oatpp/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

ENUM(UserRole, v_int32,
	VALUE(STUDENT, 1, "Student"),
	VALUE(ADMIN, 2, "Admin")
)

#include OATPP_CODEGEN_END(DTO)

namespace polyglot_lab {
	using UserRole = ::UserRole;
}