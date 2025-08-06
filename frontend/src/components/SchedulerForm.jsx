import React, { useState } from "react";
import axios from "axios";
import ResultTable from "./ResultTable";


const SchedulerForm = () => {
  const [processes, setProcesses] = useState([{ pid: 1, arrival: 0, burst: 5 }]);
  const [algorithm, setAlgorithm] = useState("fcfs");
  const [quantum, setQuantum] = useState(2);
  const [results, setResults] = useState(null);

  const handleChange = (index, field, value) => {
    const updated = [...processes];
    updated[index][field] = Number(value);
    setProcesses(updated);
  };

  const addProcess = () => {
    setProcesses([...processes, { pid: processes.length + 1, arrival: 0, burst: 1 }]);
  };

  const handleSubmit = async (e) => {
    e.preventDefault();
    const data = {
      algorithm,
      quantum,
      processes,
    };

    try {
      const res = await axios.post("http://localhost:3001/schedule", data);
      setResults(res.data);
    } catch (err) {
      console.error(err);
      alert("Error communicating with backend");
    }
  };

  return (
    <div>
      <form onSubmit={handleSubmit}>
        <label>Algorithm:</label>
        <select value={algorithm} onChange={(e) => setAlgorithm(e.target.value)}>
          <option value="fcfs">FCFS</option>
          <option value="rr">Round Robin</option>
          <option value="spn">SPN</option>
          <option value="srt">SRT</option>
          <option value="hrrn">HRRN</option>
          <option value="fb1">FB-1</option>
          <option value="fb2i">FB-2i</option>
          <option value="aging">Aging</option>
        </select>

        {(algorithm === "rr" || algorithm.startsWith("fb")) && (
          <div>
            <label>Quantum:</label>
            <input
              type="number"
              value={quantum}
              onChange={(e) => setQuantum(Number(e.target.value))}
              min="1"
              required
            />
          </div>
        )}

        <h3>Processes</h3>
        {processes.map((p, i) => (
          <div key={i}>
            <label>PID {p.pid}: </label>
            <input
              type="number"
              value={p.arrival}
              onChange={(e) => handleChange(i, "arrival", e.target.value)}
              placeholder="Arrival"
              min="0"
              required
            />
            <input
              type="number"
              value={p.burst}
              onChange={(e) => handleChange(i, "burst", e.target.value)}
              placeholder="Burst"
              min="1"
              required
            />
          </div>
        ))}

        <button type="button" onClick={addProcess}>+ Add Process</button>
        <br /><br />
        <button type="submit">Simulate</button>
      </form>

      {results && (
        <>
          <ResultTable results={results.processes} />
          
        </>
      )}
    </div>
  );
};

export default SchedulerForm;
