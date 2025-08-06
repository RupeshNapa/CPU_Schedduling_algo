const express = require("express");
const { spawn } = require("child_process");
const cors = require("cors");

const app = express();
const PORT = 3001;

app.use(cors());
app.use(express.json());

app.post("/schedule", (req, res) => {
  const inputData = req.body;

  const algoMap = {
    fcfs: 1,
    rr: 2,
    spn: 3,
    srt: 4,
    hrrn: 5,
    fb1: 6,
    aging: 7
  };

  inputData.algorithm = algoMap[inputData.algorithm] || 1;

  // Adjust path to your compiled C++ executable
  const executablePath = "C:\\Users\\User\\OneDrive\\Desktop\\CPU_Scheduling_algorithms\\backend\\script\\scheduler.exe";

  const child = spawn(executablePath);

  let output = "";
  let error = "";

  // Send input to scheduler via stdin
  child.stdin.write(JSON.stringify(inputData));
  child.stdin.end();

  child.stdout.on("data", (data) => {
    output += data.toString();
  });

  child.stderr.on("data", (data) => {
    error += data.toString();
  });

  child.on("close", (code) => {
    if (code !== 0) {
      console.error("Scheduler exited with code", code);
      console.error("Error output:", error);
      return res.status(500).json({ error: "Scheduler execution failed", details: error });
    }

    try {
      const result = JSON.parse(output);
      res.json(result);
    } catch (parseErr) {
      console.error("JSON parse error:", parseErr.message);
      res.status(500).json({ error: "Invalid JSON from scheduler", raw: output });
    }
  });
});

app.listen(PORT, () => {
  console.log(`Backend server running at http://localhost:${PORT}`);
});
