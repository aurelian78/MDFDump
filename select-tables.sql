SELECT 
    sys.tables.name AS table_name,
    sys.schemas.name AS schema_name
FROM sys.tables
    INNER JOIN sys.schemas
        ON sys.tables.schema_id = sys.schemas.schema_id