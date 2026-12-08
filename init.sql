CREATE TABLE IF NOT EXISTS products (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    category INT NOT NULL DEFAULT 0,
    price NUMERIC(10, 2) NOT NULL CHECK (price >= 0)
);

INSERT INTO products (name, category, price) VALUES
('Батон нарезной', 0, 45.50),
('Круассан', 1, 89.00);
