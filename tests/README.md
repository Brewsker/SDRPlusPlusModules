# Tests

This folder contains test projects for the solution.

## Structure

Create test projects with the naming convention: `{ProjectName}.Tests`

Example structure:
```
tests/
├── sdrModules.Tests/
│   ├── sdrModules.Tests.csproj
│   ├── UnitTests/
│   │   ├── ApplicationRunnerTests.cs
│   │   └── ...
│   ├── IntegrationTests/
│   │   ├── ApiTests.cs
│   │   └── ...
│   └── TestData/
│       ├── sample-data.json
│       └── ...
```

## Testing Standards

This template is configured for **xUnit** testing framework with:

- **xUnit** - Main testing framework
- **FluentAssertions** - Readable assertions
- **Moq** - Mocking framework
- **Coverlet** - Code coverage

## Example Test Creation

To create a new test project:

```bash
# Create test project
dotnet new xunit -n sdrModules.Tests -o tests/sdrModules.Tests

# Add reference to main project
dotnet add tests/sdrModules.Tests reference sdrModules.csproj

# Add to solution
dotnet sln add tests/sdrModules.Tests/sdrModules.Tests.csproj
```

## Running Tests

```bash
# Run all tests
dotnet test

# Run with coverage
dotnet test --collect:"XPlat Code Coverage"

# Run specific test project
dotnet test tests/sdrModules.Tests

# Run tests with watch mode
dotnet watch test
```

## Best Practices

- **Arrange-Act-Assert** pattern
- Descriptive test method names
- One assertion per test (generally)
- Use test data builders for complex objects
- Mock external dependencies
- Test edge cases and error conditions
