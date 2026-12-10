#pragma once

#include <chrono>
#include <format>
#include <regex>
#include <string>

#include "../enum/CourseLevel.hpp"
#include "../enum/UserRole.hpp"

#include "oatpp/Types.hpp"
#include "oatpp/macro/codegen.hpp"


using UtcTimestamp = std::chrono::sys_time<std::chrono::microseconds>;

UtcTimestamp now() {
    return std::chrono::floor<std::chrono::microseconds>(
        std::chrono::system_clock::now()
    );
}

#include OATPP_CODEGEN_BEGIN(DTO)

class StatusDto : public oatpp::DTO {
    DTO_INIT(StatusDto, DTO)

    DTO_FIELD(Int32, code);
    DTO_FIELD_INFO(code) {
        info->description = "Código de erro";
        info->required = false;
    }

    DTO_FIELD(String, message);
    DTO_FIELD_INFO(message) {
        info->description = "Mensagem de erro";
        info->required = false;
    }
};

class LanguageDto : public oatpp::DTO {
    DTO_INIT(LanguageDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD_INFO(id) {
        info->description = "Id";
        info->required = false;
    }

    DTO_FIELD(String, language_name);
    DTO_FIELD_INFO(language_name) {
        info->description = "Nome da língua";
        info->required = false;
    }

    DTO_FIELD(String, code);
    DTO_FIELD_INFO(code) {
        info->description = "Código da língua";
        info->required = false;
    };

    void validate() const {
        OATPP_ASSERT_HTTP(language_name && 
                          !language_name->empty() && 
                          language_name->length() <= 255,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'language_name' é obrigatório e deve ter menos de 256 caracteres");

        OATPP_ASSERT_HTTP(code && 
                          !code->empty() && 
                          code->length() < 65, 
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'code' é obrigatório e deve ter menos de 65 caracteres");
    }
};

class CourseDto : public oatpp::DTO {
    DTO_INIT(CourseDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD_INFO(id) {
        info->description = "Id";
        info->required = false;
    }

    DTO_FIELD(Int32, language_id);
    DTO_FIELD_INFO(language_id) {
        info->description = "Id da língua do curso";
        info->required = false;
    }

    DTO_FIELD(String, title);
    DTO_FIELD_INFO(title) {
        info->description = "Título do curso";
        info->required = false;
    }

    DTO_FIELD(Enum<CourseLevel>, course_level) = CourseLevel::INTRODUCTORY;
    DTO_FIELD_INFO(course_level) {
        info->description = "Nível do curso";
        info->required = false;
    }

    DTO_FIELD(Float32, workload_hours);
    DTO_FIELD_INFO(workload_hours) {
        info->description = "Horas de curso";
        info->required = false;
    }

    DTO_FIELD(Float32, price);
    DTO_FIELD_INFO(price) {
        info->description = "Preço";
        info->required = false;
    }

    void validate() const {

        OATPP_ASSERT_HTTP(language_id &&
                          language_id > 0,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'language_id' é obrigatório de deve ser maior que 0");

        OATPP_ASSERT_HTTP(title && 
                          !title->empty() && 
                          title->length() <= 255,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'title' é obrigatório e deve ter menos de 256 caracteres");

        OATPP_ASSERT_HTTP(course_level,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'course_level' é obrigatório");

        OATPP_ASSERT_HTTP(workload_hours &&
                          workload_hours > 0,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'workload_hours' é obrigatório e deve ser maior que 0");

        OATPP_ASSERT_HTTP(price &&
                          price >= 0,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'price' é obrigatório e deve ser 0 ou maior");
    }
};

class UserDto : public oatpp::DTO {
    DTO_INIT(UserDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD_INFO(id) {
        info->description = "Id";
        info->required = false;
    }

    DTO_FIELD(String, fullname);
    DTO_FIELD_INFO(fullname) {
        info->description = "Nome completo";
        info->required = false;
    }

    DTO_FIELD(String, email);
    DTO_FIELD_INFO(email) {
        info->description = "E-mail";
        info->required = false;
    }

    DTO_FIELD(String, password);
    DTO_FIELD_INFO(password) {
        info->description = "Password";
        info->required = false;
    }

    DTO_FIELD(Boolean, active) = true;
    DTO_FIELD_INFO(active) {
        info->description = "Usuário ativo";
        info->required = false;
    }

    DTO_FIELD(Enum<UserRole>, role) = UserRole::STUDENT;
    DTO_FIELD_INFO(role) {
        info->description = "Cargo do usuário";
        info->required = false;
    }


    void validate() const {
        OATPP_ASSERT_HTTP(fullname && 
                          !fullname->empty() && 
                          fullname->length() <= 255,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'fullname' é obrigatório e deve ter menos de 256 caracteres");
                
        std::regex patternEmail(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");

        OATPP_ASSERT_HTTP(email &&
                          !email->empty() &&
                          email->length() <= 255 &&
                          std::regex_match(*email, patternEmail),
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'email' é obrigatório, deve ter menos de 256 caracteres e deve seguir o padrão 'email@dominio.com'");

        std::regex passwordPattern(R"(^[a-zA-Z0-9._%+!@*&$#-]+$)");

        OATPP_ASSERT_HTTP(password &&
                          std::regex_match(*password, passwordPattern) &&
                          password->length() > 7,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'password' é obrigatório, deve ter 8 ou mais caracteres, conter 1 letra maiúscula, 1 letra minúscula e 1 caractere especial")
    }
};

class EnrollmentDto : public oatpp::DTO {
    DTO_INIT(EnrollmentDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD_INFO(id) {
        info->description = "Id";
        info->required = false;
    }

    DTO_FIELD(Int32, student_id);
    DTO_FIELD_INFO(student_id) {
        info->description = "Id do usuário matriculado no curso";
        info->required = false;
    }

    DTO_FIELD(Int32, course_id);
    DTO_FIELD_INFO(course_id) {
        info->description = "Id do curso em que o aluno está matriculado";
        info->required = false;
    }

    DTO_FIELD(Int64, enrolled_at);
    DTO_FIELD_INFO(enrolled_at) {
        info->description = "Data e hora em que a matrícula aconteceu";
        info->required = false;
    }

    DTO_FIELD(Int32, enrolled);
    DTO_FIELD_INFO(enrolled) {
        info->description = "Aluno está matriculado ou não no curso";
        info->required = false;
    }

    void validate() const {

        OATPP_ASSERT_HTTP(student_id &&
                          student_id > 0,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'student_id' é obrigatório e deve ser maior que 0")

        OATPP_ASSERT_HTTP(course_id &&
                          course_id > 0,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'course_id' é obrigatório e deve ser maior que 0")

        OATPP_ASSERT_HTTP(enrolled_at &&
                          enrolled_at > 0 &&
                          enrolled_at <= now(),
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'enrolled_at' é obrigatório e não pode ser no futuro");

        OATPP_ASSERT_HTTP(enrolled,
                          oatpp::web::protocol::http::Status::CODE_422, "O campo 'enrolled' é obrigatório");
    }
};

#include OATPP_CODEGEN_END(DTO)

namespace polyglot_lab {
    using StatusDto = ::StatusDto;
    using LanguageDto = ::LanguageDto;
    using CourseDto = ::CourseDto;
    using UserDto = ::UserDto;
    using EnrollmentDto = ::EnrollmentDto;
}