/***Escrever o Script de Migração Inicial (** **sql/001\_init.sql** **)**:
* Criar o arquivo SQL contendo as instruções de criação de tabelas com a cláusula `IF NOT EXISTS`:
  * **languages**: Campos `id` (chave primária autoincrementável), `name` e `code` (único).
  * **courses**: Campos `id`, `languageId` (chave estrangeira para `languages.id`), `title`, `level`, `workloadHours` e `price`.
  * **students**: Campos `id`, `fullName`, `email` (único) e `active` (booleano).
  * **enrollments**: Campos `id`, `studentId` (chave estrangeira), `courseId` (chave estrangeira), `enrolledAt` e `status*/

CREATE TABLE IF NOT EXISTS languages {
    id INT SERIAL NOT NULL,
    language_name VARCHAR(255),
    code VARCHAR(64) NOT NULL
};

