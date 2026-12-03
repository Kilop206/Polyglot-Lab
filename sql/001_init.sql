CREATE TYPE level AS ENUM('INTRODUTORY', 'BASIC', 'BEGINNER', 'INTERMEDIATE', 'ADVANCED', 'EXPERIENT', 'FLUENT');

CREATE TYPE enrolled AS ENUM('ENROLLED', 'UNENROLLED', 'SUSPENDED', 'GRADUATED');

CREATE TYPE user_role AS ENUM('STUDENT', 'TEACHER', 'ADMIN')

CREATE TABLE IF NOT EXISTS user {
  id SERIAL PRIMARY KEY,
  fullname VARCHAR(255) NOT NULL,
  email VARCHAR(255) UNIQUE NOT NULL,
  active BOOLEAN NOT NULL,
  user_role user_role NOT NULL
}

CREATE TABLE IF NOT EXISTS languages (
  id SERIAL PRIMARY KEY,
  language_name VARCHAR(255) NOT NULL,
  code VARCHAR(64) NOT NULL
);

CREATE TABLE IF NOT EXISTS courses (
  id SERIAL PRIMARY KEY,
  language_id INT NOT NULL,
  title VARCHAR(255) NOT NULL UNIQUE,
  course_level level NOT NULL,
  workload_hours DECIMAL(5,2) NOT NULL,
  price DECIMAL(6,2) NOT NULL,
  CONSTRAINT fk_language
      FOREIGN KEY(language_id)
        REFERENCES languages(id)
);

CREATE TABLE IF NOT EXISTS enrollments (
  id SERIAL PRIMARY KEY,
  student_id INT NOT NULL,
  course_id INT NOT NULL,
  enrolled_at TIMESTAMP NOT NULL DEFAULT NOW(),
  status enrolled NOT NULL,
  CONSTRAINT fk_student
      FOREIGN KEY(student_id)
        REFERENCES students(id),
  CONSTRAINT fk_course
      FOREIGN KEY(course_id)
        REFERENCES courses(id)
);