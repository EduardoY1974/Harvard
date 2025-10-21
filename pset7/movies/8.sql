select p.name from movies m,people p,stars s where m.title = 'Toy Story' and s.movie_id = m.id and s.person_id = p.id;
