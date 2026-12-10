#pragma once

#include "oatpp/macro/codegen.hpp"
#include "oatpp/orm/DbClient.hpp"
#include "oatpp-postgresql/orm.hpp"

#include OATPP_CODEGEN_BEGIN(DbClient)

class DatabaseClient : public oatpp::orm::DbClient {
public:

    DatabaseClient(const std::shared_ptr<oatpp::orm::Executor>& executor)
        : oatpp::orm::DbClient(executor)
    {}

// ======================================================= Language =======================================================

    QUERY(insertLanguage, 
        "INSERT INTO languages(language_name, code) VALUES (:language.language_name, :language.code);",
        Param(Object<LanguageDto>, language),
        Prepare(true))

    QUERY(getAllLanguages,
          "SELECT id, language_name, code FROM languages;")

    QUERY(getLanguageById,
          "SELECT id, language_name, code FROM languages WHERE id = :id",
          Param(Int64, id),
          Prepare(true))

    QUERY(updateLanguageById,
          "UPDATE languages"
          "SET "
          "     language_name = COALESCE(:language.language_name, language_name),"
          "     code = COALSECE(:language.code, code) "
          "WHERE id = :language.id",
          Param(Object<LanguageDto>, language),
          Prepare(true))
    
    QUERY(deleteById,
          "DELETE FROM languages WHERE id = :id;",
          Param(Int64, id),
          Prepare(true))

// ======================================================= Course ======================================================= 

    QUERY(insertCourse, 
        "INSERT INTO courses(language_id, title, course_level, workload_hours, price) "
        "VALUES (:course.language_id, :course.title, :course.course_level, course.workload_hours, course.price);",
        Param(Object<CourseDto>, course),
        Prepare(true))

    QUERY(getAllCourses,
          "SELECT id, language_id, title, course_level, workload_hours, price FROM courses;")

    QUERY(getCourseById,
          "SELECT id, language_id, title, course_level, workload_hours, price FROM courses WHERE id = :id",
          Param(Int64, id),
          Prepare(true))

    QUERY(updateLanguageById,
          "UPDATE courses"
          "SET "
          "     language_id = COALESCE(:course.language_id, language_id),"
          "     title = COALESCE(:course.title, title),"
          "     course_level = COALESCE(:course.course_level, course_level),"
          "     workload_hours = COALESCE(:course.workload_hours, workload_hours),"
          "     price = COALESCE(:course.price, price),"
          "WHERE id = :course.id",
          Param(Object<LanguageDto>, language),
          Prepare(true))
    
    QUERY(deleteById,
          "DELETE FROM courses WHERE id = :id;",
          Param(Int64, id),
          Prepare(true))

};

#include OATPP_CODEGEN_END(DbClient)
