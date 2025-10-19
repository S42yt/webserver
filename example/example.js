#!/usr/bin/env node
const firstNames = [
  "Ava", "Liam", "Noah", "Emma", "Olivia",
  "Sophia", "Mason", "Lucas", "Mia", "Amelia"
];

const lastNames = [
  "Smith", "Johnson", "Brown", "Taylor", "Anderson",
  "Thomas", "Moore", "Martin", "Lee", "Garcia"
];

function randChoice(arr) {
  return arr[Math.floor(Math.random() * arr.length)];
}

const firstname = randChoice(firstNames);
const surname = randChoice(lastNames);

console.log(JSON.stringify({ name: firstname, surname: surname }));