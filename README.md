# Помехоустойчивый архиватор файлов с кодированием Хэмминга
Данная лабораторная работа представляет из себя консольное приложение, позволяющее создать помехоустойчивый архив (автоматическое восстановление сломанных битов). <br>
Восстановление работает за счет использование кодов Хэмминга. В данной версии можно задать произвольный размер блока Хэмминга в байтах. <br>
Для обработки аргументов командной строки использована библиотека, написанная для предыдущей лабораторной - [ArgParser](https://github.com/aMadeInHeaven/ArgParser) <br>
Как пользоваться:
```text
Using:
~~ Arguments: (--arg=value | --arg value)
  REQ!: -f --f      | filename of archive * 
  Positional: files | filename(s) of files to actions with
  Optional arguments:
  -b --block | Hamming encoding block size
  (default: encode - 16)
~~ Flags: (-f --flag)
  -c --create       | Create new archive
  -l --list         | Get a list of all files in current archive
  -a --append       | Append a file(s) to archive
  -x --extract      | Extract a file(s) from archive
  -d --delete       | Delete a file(s) from archive
  -A --concatenate  | Merge archives to current
Attention:
(!) Do not use filenames more than 256 symbols.
(!) With one using application you shoud use only one flag.
(!) Deleting / Extraction files that are NOT IN archive will do nothing.
(!) Adding files that are IN archive will append it again (multiple files with same name may be in archive).
(!) Merging archives with different blocks sizes is not allowed.
```

<details>
<summary>Условия лабораторной</summary>
# Лабораторная работа 4

## Задача

Реализовать помехоустойчивый архиватор файлов без сжатия **HamArc**, объединяющий несколько файлов в один архив. Для помехоустойчивого кодирования использовать [коды Хэмминга](https://en.wikipedia.org/wiki/Hamming_code). Формат хранения данных в архиве также является частью задачи.

## Требования

* Объединять несколько файлов ( ≥ 1) в один архив в формате .haf (Hamming Archive File)
* Извлекать все или отдельные файлы из архива
* Объединять несколько архивов в один
* Восстанавливать архив при повреждениях, либо сообщать о том что это невозможно
* Возвращать список файлов в архиве

## Реализация

Консольное приложение, поддерживающее следующие аргументы командной строки:

**-c, --create**           - создание нового архива

**-f, --file=[ARCHNAME]**  - имя файла с архивом

**-l, --list**             - вывести список файлов в архиве

**-x, --extract**          - извлечь файлы из архива  (если не указано какие, то все файлы)

**-a, --append**           - добавить файл в архив

**-d, --delete**           - удалить файл из архива

**-A, --concatenate**      - смерджить два архива

**Имена файлов передаются свободными аргументами**

**Аргументы для кодирования и декодирования также передаются через командную строку** (названия и типы аргументов – часть задания)

### Примеры запуска

```
hamarc --create --file=ARCHIVE FILE1 FILE2 FILE3
```

```
hamarc -l -f ARCHIVE
```

```
hamarc --concatenate  ARCHIVE1 ARCHIVE2 -f ARCHIVE3
```


## NB

- Файлы для архивации могут оказаться очень большими
- Операции должны работать оптимально (от этого зависит итоговый балл за работу)
- Код должен быть структурирован и логично разбит на модули (от этого зависит итоговый балл за работу)
- Подумайте, как можно декомпозировать задачу
- Использование тестов будет являться преимуществом


## Теормин

1. Этапы компиляции
2. Linkage & storage duration
3. Ошибки разных этапов компиляции
4. ООП. Абстракция и Инкапсуляция
5. Классы. Специальные методы
6. Классы. Перегрузки операторов


## Deadline

| deadline | date | coeff | branch |
|----------|-----------------|-------|------------|
| 0 | 24.11.25 23:59 | 1.0 | deadline_0 |
| 1 | 01.12.25 23:59 | 0.8 | deadline_1 |
| 2 | 08.12.25 23:59 | 0.65 | deadline_2 |
| 3 | 15.12.25 00:00 | 0.5 | deadline_3 |

Максимальное количество баллов - 12
</details>