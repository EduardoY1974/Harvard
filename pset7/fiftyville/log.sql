-- Keep a log of any SQL queries you execute as you solve the mystery.

-- there is a mistake in the Pt-BR translation - Chamberlin Street is not in the table
--  10:15am at the Humphrey Street bakery
select * from crime_scene_reports where day = 28 and month = 7 and street = 'Humphrey Street';

select * from interviews where year= 2023 and  month = 7 and day = 28 and transcript like '%bakery%';

--Ruth - security footage from the bakery parking lot
--Eugene - ATM on Leggett Street
--Raymond - earliest flight out of Fiftyville tomorrow

select license_plate from bakery_security_logs where year= 2023 and  month = 7 and day = 28 and hour = 10 and minute <= 25;
--+---------------+
--| license_plate |
--+---------------+
--| R3G7486       |
--| 13FNH73       |
--| 5P2BI95       |
--| 94KL13X       |
--| 6P58WS2       |
--| 4328GD8       |
--| G412CB7       |
--| L93JTIZ       |
--| 322W7JE       |
--| 0NTHK55       |
--+---------------+

select account_number from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw';
--+----------------+
--| account_number |
--+----------------+
--| 28500762       |
--| 28296815       |
--| 76054385       |
--| 49610011       |
--| 16153065       |
--| 25506511       |
--| 81061156       |
--| 26013199       |
--+----------------+

select person_id from bank_accounts where account_number in (select account_number from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw');
--+-----------+
--| person_id |
--+-----------+
--| 686048    |
--| 514354    |
--| 458378    |
--| 395717    |
--| 396669    |
--| 467400    |
--| 449774    |
--| 438727    |
--+-----------+

select * from  people where id in (select person_id from bank_accounts where account_number in (select account_number from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw'));

--+--------+---------+----------------+-----------------+---------------+
--|   id   |  name   |  phone_number  | passport_number | license_plate |
--+--------+---------+----------------+-----------------+---------------+
--| 395717 | Kenny   | (826) 555-1652 | 9878712108      | 30G67EN       |
--| 396669 | Iman    | (829) 555-5269 | 7049073643      | L93JTIZ       |
--| 438727 | Benista | (338) 555-6650 | 9586786673      | 8X428L0       |
--| 449774 | Taylor  | (286) 555-6063 | 1988161715      | 1106N58       |
--| 458378 | Brooke  | (122) 555-4581 | 4408372428      | QX4YZN3       |
--| 467400 | Luca    | (389) 555-5198 | 8496433585      | 4328GD8       |
--| 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |
--| 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |
--+--------+---------+----------------+-----------------+---------------+

select * from  phone_calls where year= 2023 and  month = 7 and day = 28 and caller in (select phone_number from  people where id in (select person_id from bank_accounts where account_number in (select account_number from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw')));
--+-----+----------------+----------------+------+-------+-----+----------+
--| id  |     caller     |    receiver    | year | month | day | duration |
--+-----+----------------+----------------+------+-------+-----+----------+
--| 233 | (367) 555-5533 | (375) 555-8161 | 2023 | 7     | 28  | 45       |
--| 236 | (367) 555-5533 | (344) 555-9601 | 2023 | 7     | 28  | 120      |
--| 245 | (367) 555-5533 | (022) 555-4052 | 2023 | 7     | 28  | 241      |
--| 254 | (286) 555-6063 | (676) 555-6554 | 2023 | 7     | 28  | 43       |
--| 255 | (770) 555-1861 | (725) 555-3243 | 2023 | 7     | 28  | 49       |
--| 268 | (122) 555-4581 | (831) 555-0973 | 2023 | 7     | 28  | 491      |
--| 279 | (826) 555-1652 | (066) 555-9701 | 2023 | 7     | 28  | 55       |
--| 281 | (338) 555-6650 | (704) 555-2131 | 2023 | 7     | 28  | 54       |
--| 284 | (286) 555-6063 | (310) 555-8568 | 2023 | 7     | 28  | 235      |
--| 285 | (367) 555-5533 | (704) 555-5790 | 2023 | 7     | 28  | 75       |
--+-----+----------------+----------------+------+-------+-----+----------+


select * from flights where year= 2023 and  month = 7 and day = 29 and  origin_airport_id = (select id from airports where city = 'Fiftyville') order by hour;
--+----+-------------------+------------------------+------+-------+-----+------+--------+
--| id | origin_airport_id | destination_airport_id | year | month | day | hour | minute |
--+----+-------------------+------------------------+------+-------+-----+------+--------+
--| 36 | 8                 | 4                      | 2023 | 7     | 29  | 8    | 20     |
--| 43 | 8                 | 1                      | 2023 | 7     | 29  | 9    | 30     |
--| 23 | 8                 | 11                     | 2023 | 7     | 29  | 12   | 15     |
--| 53 | 8                 | 9                      | 2023 | 7     | 29  | 15   | 20     |
--| 18 | 8                 | 6                      | 2023 | 7     | 29  | 16   | 0      |
--+----+-------------------+------------------------+------+-------+-----+------+--------+

select full_name, city from airports where id = 4;
--+-------------------+---------------+
--|     full_name     |     city      |
--+-------------------+---------------+
--| LaGuardia Airport | New York City |
--+-------------------+---------------+


select * from passengers where flight_id ='36' and passport_number in (select passport_number from  people where id in (select person_id from bank_accounts where account_number in (select account_number from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw')));
--+-----------+-----------------+------+
--| flight_id | passport_number | seat |
--+-----------+-----------------+------+
--| 36        | 5773159633      | 4A   |
--| 36        | 1988161715      | 6D   |
--| 36        | 9878712108      | 7A   |
--| 36        | 8496433585      | 7B   |
--+-----------+-----------------+------+

select * from people where license_plate in (select license_plate from bakery_security_logs where year= 2023 and  month = 7 and day = 28 and hour = 10 and minute <= 25) and passport_number in (select passport_number from passengers where flight_id ='36' and passport_number in (select passport_number from  people where id in (select person_id from bank_accounts where account_number in (select account_number from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw'))));
--+--------+-------+----------------+-----------------+---------------+
--|   id   | name  |  phone_number  | passport_number | license_plate |
--+--------+-------+----------------+-----------------+---------------+
--| 467400 | Luca  | (389) 555-5198 | 8496433585      | 4328GD8       |
--| 686048 | Bruce | (367) 555-5533 | 5773159633      | 94KL13X       |
--+--------+-------+----------------+-----------------+---------------+

select * from people where license_plate in (select license_plate from bakery_security_logs where year= 2023 and  month = 7 and day = 28 and hour = 10 and minute <= 25) and passport_number in (select passport_number from passengers where flight_id ='36' and passport_number in (select passport_number from  people where id in (select person_id from bank_accounts where account_number in (select account_number from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw')))) and
phone_number in (select caller from  phone_calls where year= 2023 and  month = 7 and day = 28 and caller in (select phone_number from  people where id in (select person_id from bank_accounts where account_number in (select account_number from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw'))));
--+--------+-------+----------------+-----------------+---------------+
--|   id   | name  |  phone_number  | passport_number | license_plate |
--+--------+-------+----------------+-----------------+---------------+
--| 686048 | Bruce | (367) 555-5533 | 5773159633      | 94KL13X       |
--+--------+-------+----------------+-----------------+---------------+

select * from people where id = 686048;

select * from  phone_calls where year= 2023 and  month = 7 and day = 28 and caller
in (select phone_number from  people where id = 686048) ;
--+-----+----------------+----------------+------+-------+-----+----------+
--| id  |     caller     |    receiver    | year | month | day | duration |
--+-----+----------------+----------------+------+-------+-----+----------+
--| 233 | (367) 555-5533 | (375) 555-8161 | 2023 | 7     | 28  | 45       |
--| 236 | (367) 555-5533 | (344) 555-9601 | 2023 | 7     | 28  | 120      |
--| 245 | (367) 555-5533 | (022) 555-4052 | 2023 | 7     | 28  | 241      |
--| 285 | (367) 555-5533 | (704) 555-5790 | 2023 | 7     | 28  | 75       |
--+-----+----------------+----------------+------+-------+-----+----------+


select * from  bank_accounts where person_id = 686048;

select * from atm_transactions where year= 2023 and  month = 7 and day = 28 and atm_location = 'Leggett Street' and transaction_type = 'withdraw' and
account_number = 49610011;

select * from people where phone_number = '(375) 555-8161';
--+--------+-------+----------------+-----------------+---------------+
--|   id   | name  |  phone_number  | passport_number | license_plate |
--+--------+-------+----------------+-----------------+---------------+
--| 864400 | Robin | (375) 555-8161 | NULL            | 4V16VO0       |
--+--------+-------+----------------+-----------------+---------------+

select * from  bank_accounts where person_id = 864400;
--+----------------+-----------+---------------+
--| account_number | person_id | creation_year |
--+----------------+-----------+---------------+
--| 94751264       | 864400    | 2019          |
--+----------------+-----------+---------------+

select * from atm_transactions where year= 2023 and  month = 7 and day = 29 and account_number = 94751264;
