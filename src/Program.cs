namespace sdrModules;

/// <summary>
/// Main entry point for the sdrModules C# application.
/// This project demonstrates C# coding standards and best practices
/// as outlined in the Copilot instructions.
/// </summary>
class Program
{
    /// <summary>
    /// Application entry point that demonstrates proper C# structure,
    /// XML documentation, and coding standards.
    /// </summary>
    /// <param name="args">Command line arguments</param>
    static void Main(string[] args)
    {
        try
        {
            var applicationRunner = new ApplicationRunner();
            applicationRunner.Run(args);
        }
        catch (Exception ex)
        {
            Console.Error.WriteLine($"Application error: {ex.Message}");
            Environment.Exit(1);
        }
    }
}

/// <summary>
/// Handles the main application logic and demonstrates clean architecture principles.
/// </summary>
public class ApplicationRunner
{
    /// <summary>
    /// Runs the main application logic with proper error handling and logging.
    /// </summary>
    /// <param name="args">Command line arguments passed from Main method</param>
    public void Run(string[] args)
    {
        Console.WriteLine("?? sdrModules - Ready for Your Project!");
        Console.WriteLine("===============================================");
        Console.WriteLine();

        if (args.Length > 0)
        {
            Console.WriteLine($"Arguments received: {string.Join(", ", args)}");
        }
        else
        {
            Console.WriteLine("Use the setup scripts to create a new project from this template:");
            Console.WriteLine("  PowerShell: .\\scripts\\setup-new-project.ps1 \"MyProject\"");
            Console.WriteLine("  Batch:      .\\scripts\\setup-new-project.bat \"MyProject\"");
        }

        // Demonstrate async operation
        ProcessWorkflowAsync().Wait();

        Console.WriteLine("\n? Template verification completed successfully!");
    }

    /// <summary>
    /// Demonstrates asynchronous operations and modern C# patterns.
    /// </summary>
    /// <returns>A task representing the asynchronous operation</returns>
    private async Task ProcessWorkflowAsync()
    {
        Console.WriteLine("?? Verifying template structure...");

        // Simulate async work
        await Task.Delay(1000);

        Console.WriteLine("?? Template verification complete");
    }
}
