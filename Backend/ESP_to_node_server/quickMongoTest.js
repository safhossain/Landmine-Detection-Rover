require('dotenv').config();

const { MongoClient } = require('mongodb');

const uri = process.env.MONGO_DB_API;

const client = new MongoClient(uri);

async function connectToMongo() {
  try {
    await client.connect();
    console.log("Connected successfully to MongoDB!");

    const adminDb = client.db().admin();
    const databasesList = await adminDb.listDatabases();
    console.log("Databases:");
    databasesList.databases.forEach(db => console.log(` - ${db.name}`));
    
  } catch (error) {
    console.error("Error connecting to MongoDB:", error);
  } finally {    
    await client.close();
  }     
}

connectToMongo();
