#pragma once

#include "./enum/CourseLevel.hpp"

#include "oatpp/Types.hpp"
#include "oatpp/macro/codegen.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class StatusDto : public oatpp::DTO {
    DTO_INIT(StatusDto, DTO)

    DTO_FIELD(Int32, oatpp::DTO::code);
    DTO_FIELD(String, message)
}

class LanguageDto : public oatpp::DTO {
    DTO_INIT(LanguageDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD(String, language_name);
    DTO_FIELD(String, code);

    void validate() const {
        OATPP_ASSERT_HTTP(language_name && 
                          !language_name->empty() && 
                          !language_name->length() <= 255,
                          Status::CODE_400, "O campo 'language_name' é obrigatório e deve ter menos de 256 caracteres.");

        OATPP_ASSERT_HTTP(code && 
                          !code->empty() && 
                          !code->length() < 65, 
                          Status::CODE_400, "O campo 'code' é obrigatório e deve ter menos de 65 caracteres.");
    }
};

class CoursesDto : public oatpp::DTO {
    DTO_INIT(CoursesDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, language_id)
    DTO_FIELD(String, title);
    DTO_FIELD(Enum<CourseLevel>, course_level) = CourseLevel::Introdutory;
    DTO_FIELD(Float32, workload_hours);
    DTO_FIELD(Float32, price);

    void validate() const {

        OATPP_ASSERT_HTTP(language_id &&
                          language_id > 0,
                          Status::CODE_422, "O campo 'language_id' é obrigatório de deve ser maior que 0")

        OATPP_ASSERT_HTTP(title && 
                          !title->empty() && 
                          title->length() <= 255,
                          Status::CODE_422, "O campo 'title' é obrigatório e deve ter menos de 256 caracteres.");

        OATPP_ASSERT_HTTP(workload_hours && 
                          !workload_hourse->empty() &&
                          workload_hours > 0,
                          Status::CODE_422, "O campo 'workload_hours' é obrigatório e deve ser maior que 0");

        OATPP_ASSERT_HTTP(price &&
                          !price->empty() &&
                          price >= 0,
                          Status::CODE_422, "O campo 'price' é obrigatório e deve ser 0 ou maior")

        OATPP_ASSERT_HTTP()
    }
};

class LanguageDto : public oatpp::DTO {
    DTO_INIT(LanguageDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD(String, language_name);
    DTO_FIELD(String, code);

    void validate() const {
        OATPP_ASSERT_HTTP(language_name && 
                          !language_name->empty() && 
                          !language_name->length() <= 255,
                          Status::CODE_400, "O campo 'language_name' é obrigatório e deve ter menos de 256 caracteres.");

        OATPP_ASSERT_HTTP(language_name && 
                          !language_name->empty() && 
                          !language_name->length() <= 255, 
                          Status::CODE_400, "O campo 'code' é obrigatório e deve ter menos de 64 caracteres.");
    }
};

class LanguageDto : public oatpp::DTO {
    DTO_INIT(LanguageDto, DTO)

    DTO_FIELD(Int32, id);
    DTO_FIELD(String, language_name);
    DTO_FIELD(String, code);

    void validate() const {
        OATPP_ASSERT_HTTP(language_name && 
                          !language_name->empty() && 
                          !language_name->length() <= 255,
                          Status::CODE_400, "O campo 'language_name' é obrigatório e deve ter menos de 256 caracteres.");

        OATPP_ASSERT_HTTP(language_name && 
                          !language_name->empty() && 
                          !language_name->length() <= 255, 
                          Status::CODE_400, "O campo 'code' é obrigatório e deve ter menos de 64 caracteres.");
    }
};

#include OATPP_CODEGEN_END(DTO)