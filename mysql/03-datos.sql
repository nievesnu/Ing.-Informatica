/*
  Recuerda que deshabilitar la opción "Enable foreign key checks" para evitar problemas a la hora de importar el script.
*/
use thee_wouuus;

TRUNCATE TABLE `calificaciones`;
TRUNCATE TABLE `clientes`;
TRUNCATE TABLE `generos`;
TRUNCATE TABLE `prestamo`;
TRUNCATE TABLE `ventas`;
TRUNCATE TABLE `vinilos`;

--
-- Volcado de datos para la tabla `clientes`
--

INSERT INTO `clientes` (`id_cliente`, `nombre`, `direccion`, `telefono`, `email`, `password`) VALUES
(1, 'Juan Pérez', 'Calle Falsa 123', '555-1234', 'juanperez@email.com', 'Yc%8f^W#jv$2@9'),
(2, 'María González', 'Avenida Siempreviva 456', '555-5678', 'mariagonzalez@email.com','zG4u6L#Hs7Dq$@1'),
(3, 'Pedro Ramírez', 'Calle del Sol 789', '555-9101', 'pedroramirez@email.com','3mT%bV7SdRfP9x#');

--
-- Volcado de datos para la tabla `generos`
--

INSERT INTO `generos` (`id_genero`, `nombre_genero`, `descripcion_genero`) VALUES
(1, 'Rock progresivo', 'Género musical que se caracteriza por su complejidad instrumental y temática'),
(2, 'Pop', 'Género musical comercial, accesible y pegajoso'),
(3, 'Grunge', 'Género musical originario del noroeste de Estados Unidos que se caracteriza por su sonido sucio y distorsionado');

--
-- Volcado de datos para la tabla `vinilos`
--

INSERT INTO `vinilos` (`id_vinilo`, `titulo`, `artista`, `anio_lanzamiento`, `genero`, `id_genero`, `descripcion`, `valor`)
VALUES 
(1, 'Abbey Road', 'The Beatles', 1969, 'Rock', 1, 'El undécimo álbum de estudio de la banda de rock británica The Beatles', 25.99),
(2, 'Agila', 'Extremoduro', 1996, 'Rock', 1, 'El quinto álbum de estudio de la banda española de rock Extremoduro', 19.99),
(3, 'BSO High School Musical', 'Varios Artistas', 2006, 'Pop', 2, 'Banda sonora de la película de Disney Channel High School Musical', 15.99);

--
-- Índices para tablas volcadas
--

--
-- Indices de la tabla `calificaciones`
--
ALTER TABLE `calificaciones`
  ADD PRIMARY KEY (`id_calificacion`),
  ADD KEY `id_cliente` (`id_cliente`),
  ADD KEY `id_vinilo` (`id_vinilo`);

--
-- Indices de la tabla `clientes`
--
ALTER TABLE `clientes`
  ADD PRIMARY KEY (`id_cliente`);

--
-- Indices de la tabla `generos`
--
ALTER TABLE `generos`
  ADD PRIMARY KEY (`id_genero`);


--
-- Indices de la tabla `prestamo`
--
ALTER TABLE `prestamo`
  ADD PRIMARY KEY (`id`),
  ADD KEY `fk_vinilos` (`id_vinilo`),
  ADD KEY `fk_clientes` (`id_cliente`);

--
-- Indices de la tabla `ventas`
--
ALTER TABLE `ventas`
  ADD PRIMARY KEY (`id_venta`),
  ADD KEY `id_cliente` (`id_cliente`),
  ADD KEY `id_vinilo` (`id_vinilo`);

--
-- Indices de la tabla `vinilos`
--
ALTER TABLE `vinilos`
  ADD PRIMARY KEY (`id_vinilo`),
  ADD KEY `fk_genero` (`id_genero`);


--
-- AUTO_INCREMENT de las tablas volcadas
--

--
-- AUTO_INCREMENT de la tabla `clientes`
--
ALTER TABLE `clientes`
  MODIFY `id_cliente` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT de la tabla `prestamo`
--
ALTER TABLE `prestamo`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT de la tabla `ventas`
--
ALTER TABLE `ventas`
  MODIFY `id_venta` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT de la tabla `vinilos`
--
ALTER TABLE `vinilos`
  MODIFY `id_vinilo` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- Restricciones para tablas volcadas
--

--
-- Filtros para la tabla `calificaciones`
--
ALTER TABLE `calificaciones`
  ADD CONSTRAINT `calificaciones_ibfk_1` FOREIGN KEY (`id_cliente`) REFERENCES `clientes` (`id_cliente`),
  ADD CONSTRAINT `calificaciones_ibfk_2` FOREIGN KEY (`id_vinilo`) REFERENCES `vinilos` (`id_vinilo`);

--
-- Filtros para la tabla `prestamo`
--
ALTER TABLE `prestamo`
  ADD CONSTRAINT `fk_clientes` FOREIGN KEY (`id_cliente`) REFERENCES `clientes` (`id_cliente`),
  ADD CONSTRAINT `fk_vinilos` FOREIGN KEY (`id_vinilo`) REFERENCES `vinilos` (`id_vinilo`);

--
-- Filtros para la tabla `ventas`
--
ALTER TABLE `ventas`
  ADD CONSTRAINT `ventas_ibfk_1` FOREIGN KEY (`id_cliente`) REFERENCES `clientes` (`id_cliente`),
  ADD CONSTRAINT `ventas_ibfk_2` FOREIGN KEY (`id_vinilo`) REFERENCES `vinilos` (`id_vinilo`);

--
-- Filtros para la tabla `vinilos`
--
ALTER TABLE `vinilos`
  ADD CONSTRAINT `fk_genero` FOREIGN KEY (`id_genero`) REFERENCES `generos` (`id_genero`);
COMMIT;
