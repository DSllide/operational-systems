# Лабораторна робота №3. Життєвий цикл процесів

```bash
gcc -Wall -Wextra -pedantic -o process_demo process_demo.c
gcc -Wall -Wextra -pedantic -o worker_children worker_children.c
./process_demo
./process_demo ls
./process_demo no-such-program-xyz
ulimit -c 0
./worker_children
./worker_children
```

У батька `fork` повертає PID нащадка, у нащадка — 0, при помилці — -1. Після `fork` обидва процеси продовжують виконання з одного місця, але мають свої адресні простори. `fflush(NULL)` виводить буферизовані рядки до розгалуження та до заміни образу процесу.

Для `echo` між повідомленнями про PID і статус з’являється «Нащадок запустив команду echo». У варіанті `ls` там буде список файлів. Успішний `execlp` запускає нову програму в нащадку з тим самим PID. Якщо файл програми відсутній, `execlp` повертає помилку `ENOENT`, `perror` її показує, а `_exit(127)` задає статус нащадка.

`waitpid(pid, &status, 0)` чекає на конкретний процес і повертає його PID. Статус треба розібрати макросами: `WIFEXITED` і `WEXITSTATUS` для звичайного виходу, `WIFSIGNALED` і `WTERMSIG` для завершення сигналом.

У `worker_children` очікуються 10, SIGABRT (6 у Linux) і 12. Середній нащадок викликає `abort()`. Звіт друкується в порядку 0, 1, 2, бо батько викликає `waitpid` за порядком створення. Планувальник може завершити їх у іншому порядку.
